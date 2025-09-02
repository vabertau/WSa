#include "webserv.hpp"

std::string to_string(int value)
{
	std::ostringstream oss;
	oss << value;
	return oss.str();
}

std::string extractFilename(const std::string &url)
{
	size_t lastSlash = url.find_last_of('/');
	if (lastSlash == std::string::npos || lastSlash == url.length() - 1)
		return "upload_" + to_string(std::time(NULL));
	return url.substr(lastSlash + 1);
}

HttpResponse POST(HttpRequest &request, const MyServerConfig &server, const LocationConfig &location)
{
	HttpResponse response;

	if (!location.isValidMethod("POST"))
	{
		logger->error("Method not allowed", "POST");
		response.statusCode = 405;
		response.reasonPhrase = "Method Not Allowed";
		return response;
	}

	std::string uploadDir =  getPath(location.getUploadStore().empty() ? server.getRoot() : location.getUploadStore(), server, location);

	// Valider le dossier
	struct stat st;
	if (stat(uploadDir.c_str(), &st) != 0 || !S_ISDIR(st.st_mode))
	{
		logger->error("Invalid upload dir: " + uploadDir, "POST");
		response.statusCode = 500;
		response.reasonPhrase = "Upload directory error";
		return response;
	}


	// Extraire le nom du fichier à partir de l'URL
	std::string filename = extractFilename(request.url);
	std::string path = uploadDir + "/" + filename;

	std::cout << path << std::endl;

	if (path.find(server.getRoot()) != 0 && path.find(uploadDir) != 0)
	{
		logger->error("Suspicious path: " + path, "POST");
		response.statusCode = 403;
		response.reasonPhrase = "Forbidden";
		return response;
	}

	if (access(path.c_str(), F_OK) == 0)
	{
		logger->error("File already exists: " + path, "POST");
		response.statusCode = 409;
		response.reasonPhrase = "Conflict";
		return response;
	}

	std::ofstream file(path.c_str(), std::ios::binary);
	if (!file.is_open())
	{
		logger->error("Failed to open file: " + path, "POST");
		response.statusCode = 500;
		response.reasonPhrase = "Internal Server Error";
		return response;
	}

	file << request.body;
	
	file.close();

	logger->info("File created at: " + path, "POST");

	response.statusCode = 201;
	response.reasonPhrase = "Created";
	response.headers["Location"] = request.url;
	return response;
}
