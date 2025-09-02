
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept> // Pour les exceptions
#include "../includes/http_response.hpp"
#include "../includes/cgi_handler.hpp"
#include "../includes/http_request.hpp"



// les HEADERS comme host 
// content length
// tranfert encoding

#define MAIN_NB 9

#if MAIN_NB == 3
int main() {
    try {
        ConfigParser parser("config.conf");
        const std::vector<ServerConfig>& servers = parser.getServers();

        for (size_t i = 0; i < servers.size(); ++i) {
            std::cout << "Serveur " << i + 1 << " écoute sur " << servers[i].host << ":" << servers[i].port << "\n";
            for (size_t j = 0; j < servers[i].locations.size(); ++j) {
                std::cout << "  Location: " << servers[i].locations[j].path << "\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
    }
    return 0;
}
#endif


#if MAIN_NB == 2
int main() {
    std::string scriptPath = "./cgi-bin/test_php.php"; // Assure-toi que le script est à cet emplacement
    std::string body = "data=test";

    std::cout << "--- CGI Execution ---\n";
    std::cout << CGIHandler::executeCGI(scriptPath, body) << std::endl;

    return 0;
}
#endif

#if MAIN_NB == 0
int main() {
    // Exemple de création de réponse
    HttpResponse successResponse;
    successResponse.httpVersion = "HTTP/1.1";
    successResponse.statusCode = 200;
    successResponse.reasonPhrase = "OK";
    successResponse.headers["Content-Type"] = "text/html";
    successResponse.body = "<html><body>Hello, World!</body></html>";

    std::cout << generateHttpResponse(successResponse) << "\n";

    // Exemple d'utilisation de handlePostError
    std::cout << generateHttpResponse(handlePostError("bad_request")) << "\n";
    std::cout << generateHttpResponse(handlePostError("missing_content_length")) << "\n";
    std::cout << generateHttpResponse(handlePostError("payload_too_large")) << "\n";

    return 0;
}

#endif

#if MAIN_NB == 5

int main() {
    std::string rawRequest = 
        "GET /index.html HTTP/1.1\r\n"
        "Host: localhost\r\n"
        "User-Agent: Mozilla/5.0\r\n"
        "\r\n";

    try {
        HttpRequest request = parseHttpRequest(rawRequest);
        std::cout << "Méthode: " << request.method << std::endl;
        std::cout << "URL demandée: " << request.url << std::endl;
        std::cout << "Version HTTP: " << request.httpVersion << std::endl;
    } catch (const HttpRequestError& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
    }

    return 0;
}
#endif


#if MAIN_NB == 5
int main() {
    std::vector<std::string> scripts = {
        "cgi-bin/test.py",
        "cgi-bin/test.pl",
        "cgi-bin/test.php",
        "cgi-bin/test.sh"
    };

    for (size_t i = 0; i < scripts.size(); i++) {
        std::cout << "Testing: " << scripts[i] << std::endl;
        CGIHandler cgiHandler;
        std::string output = cgiHandler.executeCGI(scripts[i], "");
        std::cout << "Output:\n" << output << "\n-----------------\n";
    }

    return 0;
}
#endif

#if MAIN_NB == 1
int main() {
    // Exemple 1 : Réponse 200 OK
    HttpResponse successResponse;
    successResponse.httpVersion = "HTTP/1.1";
    successResponse.statusCode = 200;
    successResponse.reasonPhrase = "OK";

    // Initialisation des en-têtes sans liste d'initialisation
    successResponse.headers["Content-Type"] = "text/plain";
    successResponse.headers["Content-Length"] = "7";

    successResponse.body = "Success";

    std::cout << "--- 200 OK Response ---\n";
    std::cout << generateHttpResponse(successResponse) << "\n";

    // Exemple 2 : Réponse 400 Bad Request
    std::cout << "--- 400 Bad Request Response ---\n";
    std::cout << generateHttpResponse(handlePostError("bad_request")) << "\n";

    // Exemple 3 : Réponse 411 Length Required
    std::cout << "--- 411 Length Required Response ---\n";
    std::cout << generateHttpResponse(handlePostError("missing_content_length")) << "\n";

    // Exemple 4 : Réponse 413 Payload Too Large
    std::cout << "--- 413 Payload Too Large Response ---\n";
    std::cout << generateHttpResponse(handlePostError("payload_too_large")) << "\n";

    return 0;
}

#endif

#if MAIN_NB == 7

#include "../includes/webserv.hpp"

MultiLogger *logger = NULL;

void	useRequest(HttpRequest &request, Config &config) 
{
	RequestType::RequestType	type = requestType(request.method);

	logger->info("New request received");
	if (type == RequestType::GET)
		GET(request, config, getLocation(request.url, config));
	else if (type == RequestType::POST)
		POST(request, config, getLocation(request.url, config));
	else if (type == RequestType::DELETE)
		DELETE(request, config, getLocation(request.url, config));
	else {
		logger->error("Unknown request type", "useRequest");
		request.body = "<html><body><h1>405 Method Not Allowed</h1></body></html>";
	}
}

bool	initConfig(Config &config)
{
	MyServerConfig server;
	server.setPort(8080);
	server.setName("localhost");
	server.setRoot("./test");
	server.setUploadDir("/var/www/uploads");
	server.setAutoindex(true);
	server.addIndexFile("test");

	server.addErrorPage(404, "/var/www/html/errors/404.html");
	server.addErrorPage(500, "/var/www/html/errors/500.html");
	server.addErrorPage(403, "/var/www/html/errors/403.html");

	server.addCgiHandler("php", "php-cgi");
	server.addAllowMethod("POST");

	LocationConfig rootLocation;
	rootLocation.setPath("/tes");
	rootLocation.setAutoindex(true);
	rootLocation.setClientMaxBodySize(1048576);
	rootLocation.setAlias("./test");
	rootLocation.addAllowMethod("GET");
	rootLocation.addAllowMethod("POST");
	rootLocation.addDefaultFile("index.html");
	server.addLocation(rootLocation);

	LocationConfig uploadLocation;
	uploadLocation.setPath("/uploads");
	uploadLocation.addAllowMethod("POST");
	uploadLocation.addAllowMethod("DELETE");
	uploadLocation.addAllowMethod("GET");
	uploadLocation.setAlias("./test/upload");
	uploadLocation.setAutoindex(false);
	uploadLocation.setClientMaxBodySize(52428800);
	uploadLocation.addDefaultFile("index.html");
	server.addLocation(uploadLocation);

	config.addServer(server);

	return true;
}

int	main()
{
	Config		config;

	logger = new MultiLogger();
	logger->addLogger(new ConsoleLogger());
	logger->addLogger(new FileLogger());

	logger->log("Starting server(s)...");
	int numberOfServers = config.getNumberServers();

	std::stringstream ss;
	ss << numberOfServers;
	std::string numberOfServersStr = ss.str();
	logger->log(numberOfServersStr + " server(s) initialized.");
	std::string rawRequest = 
		"POST /uploads/test.html HTTP/1.1\r\n"
		"Host: localhost\r\n"
		"User-Agent: Mozilla/5.0\r\n"
		"Content-Type: text/html\r\n"
		"Content-Length: 134\r\n"
		"\r\n"
		"<html>\r\n"
		"\t<body>\r\n"
		"\t\t<h1>Welcome to the test page!</h1>\r\n"
		"\t\t<p>This is a simple HTML body sent via a POST request.</p>\r\n"
		"\t</body>\r\n"
		"</html>";

	try {
		HttpRequest request = parseHttpRequest(rawRequest);
		useRequest(request, config);
		std::cout << request.body << std::endl;
		rawRequest = 
			"GET /tes/upload/test.html HTTP/1.1\r\n"
			"Host: localhost\r\n"
			"User-Agent: Mozilla/5.0\r\n"
			"Content-Type: text/html\r\n"
			"\r\n";
		request = parseHttpRequest(rawRequest);
		useRequest(request, config);
		std::cout << request.body << std::endl;
		rawRequest = 
			"DELETE /uploads/test.html HTTP/1.1\r\n"
			"Host: localhost\r\n"
			"User-Agent: Mozilla/5.0\r\n"
			"Content-Type: text/html\r\n"
			"\r\n";
		request = parseHttpRequest(rawRequest);
		useRequest(request, config);
		std::cout << request.body << std::endl;
	} catch (const HttpRequestError& e) {
		std::cerr << "Erreur: " << e.what() << std::endl;
	}
	return 0;
}


#endif