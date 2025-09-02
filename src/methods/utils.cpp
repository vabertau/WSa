#include "webserv.hpp"

RequestType::RequestType requestType(const std::string &request)
{
	if (request.compare("GET") == 0)
		return RequestType::GET;
	else if (request.compare("POST") == 0)
		return RequestType::POST;
	else if (request.compare("DELETE") == 0)
		return RequestType::DELETE;
	return RequestType::UNKNOWN;
}

const LocationConfig &getLocation(const std::string &path, const MyServerConfig &server)
{
	const std::set<LocationConfig, LocationComparator> &locations = server.getLocations();
	const LocationConfig *matchedLocation = NULL;

	for (std::set<LocationConfig>::iterator it = locations.begin(); it != locations.end(); ++it)
	{
		const std::string &route = it->getPath();

		if (path.compare(0, route.size(), route) == 0)
		{
			if (route == "/" || path.size() == route.size() || (path.size() > route.size() && path[route.size()] == '/'))
			{
				if (!matchedLocation || route.size() > matchedLocation->getPath().size())
					matchedLocation = &(*it);
			}
		}
	}

	if (!matchedLocation)
	{
		static const LocationConfig defaultLocation;
		return defaultLocation;
	}
	return *matchedLocation;
}

std::string intToString(int n)
{
	std::stringstream ss;
	ss << n;
	return ss.str();
}

void getErrorPage(std::string path, HttpResponse &response, const MyServerConfig &server, const LocationConfig &location)
{
	(void)path;
	if (!location.getPath().empty() && response.statusCode < 400)
		return;

	std::string errorPath = location.getErrorPage(404);
	if (errorPath.empty())
		errorPath = server.getErrorPage(response.statusCode);
	if (!errorPath.empty())
	{
		std::ifstream errorFile(getPath(errorPath.c_str(), server, location, true).c_str(), std::ios::in | std::ios::binary);
		if (errorFile.is_open())
		{
			std::string content((std::istreambuf_iterator<char>(errorFile)), std::istreambuf_iterator<char>());
			response.body = content;
			response.headers["Content-Type"] = "text/html";
			return;
		}
	}
}

void splitHostPort(const std::string &input, std::string &host, int &port)
{
	std::string::size_type pos = input.find(':');
	if (pos != std::string::npos)
	{
		host = input.substr(0, pos);
		port = atoi(input.substr(pos + 1).c_str());
	}
	else
	{
		host = input;
		port = 80;
	}
}

const MyServerConfig *getServer(HttpRequest &request, Config &config)
{
	std::string hostname;
	int port;
	const int numberServer = config.getNumberServers();

	splitHostPort(request.headers["Host"], hostname, port);

	for (int i = 0; i < numberServer; i++)
	{
		const MyServerConfig &server = config.getServer(i);
		if (trim(request.headers["Host"]) == trim(server.getName()) || (port == server.getPort() && hostname == server.getIp()))
		{
			return &server;
		}
	}
	return NULL;
}

std::string useRequest(HttpRequest &request, Config &config)
{
	HttpResponse response;
	std::stringstream length;
	const MyServerConfig *server = getServer(request, config);
	if (!server)
	{
		response.statusCode = 400;
		response.reasonPhrase = "Bad Request";
		response.headers = request.headers;
		response.httpVersion = request.httpVersion;
		if (response.body.empty())
		{
			std::stringstream ss;
			ss << response.statusCode << " " << response.reasonPhrase;
			response.body = ss.str();
		}
		length << response.body.length();
		response.headers["Content-Length"] = length.str();
		return generateHttpResponse(response);
	}

	const LocationConfig &location = getLocation(request.url, *server);
	std::string path = resolveTryFiles(request.url, *server, location);

	switch (requestType(request.method))
	{
	case RequestType::GET:
		response = GET(path, request, location);
		break;
	case RequestType::POST:
		response = POST(request, *server, location);
		break;
	case RequestType::DELETE:
		response = DELETE(path, location);
		break;
	default:
		logger->error("Unknown request type", "useRequest");
		response.statusCode = 405;
		response.reasonPhrase = "Method Not Allowed";
	}

	// Copier les en-têtes et la version HTTP de la requête
	response.headers = request.headers;
	response.httpVersion = request.httpVersion;

	// Si le corps de la réponse est vide, on le remplit avec le code HTTP et son message
	if (response.body.empty())
	{
		std::stringstream ss;
		ss << response.statusCode << " " << response.reasonPhrase;
		response.body = ss.str();
	}

	// Gestion des pages d'erreur personnalisées
	getErrorPage(path, response, *server, location);

	// Calcul de la taille du corps et mise à jour de l'en-tête Content-Length
	length << response.body.length();
	response.headers["Content-Length"] = length.str();

	// Génération de la réponse HTTP finale
	return generateHttpResponse(response);
}
