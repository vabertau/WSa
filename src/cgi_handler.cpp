#include "webserv.hpp"
#include "cgi_handler.hpp"
#include <sstream> // Ajoute cet include en haut du fichier

std::string CGIHandler::dirname(const std::string &path)
{
	size_t pos = path.find_last_of('/');
	return (pos == std::string::npos) ? "." : path.substr(0, pos);
}

bool isCGIRequest(const HttpRequest &request)
{
	// Déclaration d'un tableau d'extensions CGI (pas de std::vector directement initialisé)
	static const char *cgiExtensions[] = {".py", ".php", ".pl", ".sh"};
	static const size_t numExtensions = sizeof(cgiExtensions) / sizeof(cgiExtensions[0]);

	// Récupère l'URL demandée
	const std::string &url = request.url;

	// Cherche la dernière occurrence de '.'
	size_t dotPos = url.find_last_of('.');
	if (dotPos == std::string::npos)
		return false; // Pas d'extension trouvée

	// Extrait l'extension
	std::string extension = url.substr(dotPos);

	// Vérifie si l'extension est dans la liste
	for (size_t i = 0; i < numExtensions; ++i)
	{
		if (extension == cgiExtensions[i])
			return true;
	}
	return false;
}

void executeCGIRequest(int client_fd, HttpRequest request, LocationConfig loc, const MyServerConfig &server)
{
	{
		logger->info("CGI request detected", "eventLoop");

		try
		{
			std::string relativePath = request.url.substr(loc.getPath().length());
			// printf("Relative path for CGI script: %s\n", relativePath.c_str());
			std::string scriptFullPath = getPath(relativePath, server, loc, false);

			std::ifstream script(scriptFullPath.c_str());
			if (!script.is_open())
			{
				logger->error("CGI script not found: " + scriptFullPath, "eventLoop");
				sendErrorResponse(client_fd, request);
				return;
			}

			std::string cgiOutput = CGIHandler::executeCGI(scriptFullPath, request.body);

			HttpResponse response;
			response.statusCode = 200;
			response.reasonPhrase = "OK";
			response.httpVersion = request.httpVersion;
			response.headers["Content-Type"] = "text/html";
			
			// Après avoir récupéré cgiOutput :
			size_t header_end = cgiOutput.find("\r\n\r\n");
			if (header_end == std::string::npos)
				header_end = cgiOutput.find("\n\n");

			std::string cgi_headers, cgi_body;
			if (header_end != std::string::npos) {
				cgi_headers = cgiOutput.substr(0, header_end);
				cgi_body = cgiOutput.substr(header_end + ((cgiOutput[header_end] == '\r') ? 4 : 2));
			} else {
				cgi_body = cgiOutput;
			}

			// Cherche Content-Type dans les headers CGI
			std::string content_type = "text/html";
			size_t ct_pos = cgi_headers.find("Content-Type:");
			if (ct_pos != std::string::npos) {
				size_t ct_end = cgi_headers.find('\n', ct_pos);
				content_type = cgi_headers.substr(ct_pos + 13, ct_end - ct_pos - 13);
				// Trim
				while (!content_type.empty() && (content_type[0] == ' ' || content_type[0] == '\t'))
					content_type = content_type.substr(1);
				while (!content_type.empty() && (content_type[content_type.size()-1] == '\r' || content_type[content_type.size()-1] == '\n'))
					content_type = content_type.substr(0, content_type.size()-1);
			}

			response.headers["Content-Type"] = content_type;
			response.body = cgi_body;
			std::ostringstream oss;
			oss << response.body.size();
			response.headers["Content-Length"] = oss.str();

			std::string response_str = generateHttpResponse(response);
			sendResponse(client_fd, response_str);
		}
		catch (const std::exception &e)
		{
			logger->error("Exception while handling CGI: " + std::string(e.what()), "eventLoop");
			sendErrorResponse(client_fd, request, 500, "Internal Server Error");
		}
	}
}

std::string CGIHandler::executeCGI(const std::string &scriptPath, const std::string &body)
{
	int pipe_in[2];	 // Parent → enfant (body vers stdin)
	int pipe_out[2]; // Enfant → parent (stdout du script)

	if (pipe(pipe_in) == -1 || pipe(pipe_out) == -1)
	{
		return "Error: pipe failed";
	}

	pid_t pid = fork();
	if (pid == -1)
	{
		close(pipe_in[0]);
		close(pipe_in[1]);
		close(pipe_out[0]);
		close(pipe_out[1]);
		return "Error: fork failed";
	}

	if (pid == 0)
	{						// Processus enfant
		close(pipe_out[0]); // Ferme la lecture de la sortie
		close(pipe_in[1]);	// Ferme l'écriture de l'entrée

		dup2(pipe_in[0], STDIN_FILENO);	  // Redirige stdin
		dup2(pipe_out[1], STDOUT_FILENO); // Redirige stdout

		close(pipe_in[0]);
		close(pipe_out[1]);

		// Chemin complet du script à exécuter
		std::string fullPath = scriptPath;
		std::string dir = fullPath.substr(0, fullPath.find_last_of('/'));	// ./test/upload
		std::string file = fullPath.substr(fullPath.find_last_of('/') + 1); // test.py

		char *args[] = {const_cast<char *>(file.c_str()), NULL};

		char *envp[] = {
			const_cast<char *>("GATEWAY_INTERFACE=CGI/1.1"),
			const_cast<char *>("SERVER_PROTOCOL=HTTP/1.1"),
			const_cast<char *>("REDIRECT_STATUS=200"),
			NULL};

		if (chdir(dir.c_str()) == -1)
		{
			perror("chdir failed");
			exit(1);
		}

		std::string execPath = "./" + file;
		execve(execPath.c_str(), args, envp); // Lance le script
		// perror("execve failed" + args[0]);     // Si on revient ici, c’est une erreur
		// std::string errMsg = "execve failed: " + std::string(getcwd());
		// perror(errMsg.c_str());

		exit(1);
	}
	else
	{						// Processus parent
		close(pipe_in[0]);	// Ferme lecture stdin
		close(pipe_out[1]); // Ferme écriture stdout

		if (!body.empty())
			write(pipe_in[1], body.c_str(), body.size());
		close(pipe_in[1]); // Fin d’écriture

		char buffer[1024];
		std::string output;
		ssize_t bytesRead;
		while ((bytesRead = read(pipe_out[0], buffer, sizeof(buffer) - 1)) > 0)
		{
			buffer[bytesRead] = '\0';
			output += buffer;
		}
		close(pipe_out[0]);

		int status;
		waitpid(pid, &status, 0);
		if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
			return "Error: CGI script execution failed";
		return output;
	}
}
