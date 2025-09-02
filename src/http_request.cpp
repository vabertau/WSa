
#include "../includes/http_request.hpp"
#include <sstream>
#include <set>
#include <cstdlib>
#include <iostream>
#include <vector>

bool setBadRequestBool(HttpRequest &request, int code = 400, const std::string &msg = "Bad Request")
{
	request.error = msg;
	request.errorCode = code;
	return false;
}

HttpRequest setBadRequest(HttpRequest &request, int code = 400, const std::string &msg = "Bad Request")
{
	request.error = msg;
	request.errorCode = code;
	return request;
}

bool parseHeaderHttpRequest(std::istream &requestStream, HttpRequest &request, std::string &line)
{
	if (!std::getline(requestStream, line))
		return setBadRequestBool(request);

	std::istringstream lineStream(line);
	if (!(lineStream >> request.method >> request.url >> request.httpVersion))
		return setBadRequestBool(request);

	// Vérification de la version HTTP
	if (request.httpVersion != "HTTP/1.1")
		return setBadRequestBool(request, 505, "HTTP Version Not Supported");

	// Lecture des headers
	while (std::getline(requestStream, line) && !line.empty() && line != "\r")
	{
		size_t separatorPos = line.find(": ");
		if (separatorPos != std::string::npos)
		{
			std::string headerKey = line.substr(0, separatorPos);
			std::string headerValue = line.substr(separatorPos + 2);
			request.headers[headerKey] = headerValue;
		}
		else if (!line.empty() && line != "\r")
			return setBadRequestBool(request);
	}
	// Vérifier la présence du header "Host" pour HTTP/1.1
	if (request.httpVersion == "HTTP/1.1" && request.headers.find("Host") == request.headers.end())
		return setBadRequestBool(request);
	return true;
}
HttpRequest parseHttpRequestPost(std::istringstream &requestStream, HttpRequest &request)
{
	std::map<std::string, std::string>::iterator contentLengthIt = request.headers.find("Content-Length");
	if (contentLengthIt != request.headers.end())
	{
		int contentLength = std::atoi(contentLengthIt->second.c_str());

		char *buffer = new char[contentLength + 1];
		requestStream.read(buffer, contentLength);

		// if (requestStream.gcount() != contentLength)
		// {
		// 	delete[] buffer;
		// 	return setBadRequest(request, 411, "Length Required");
		// }

		buffer[contentLength] = '\0';
		request.body = std::string(buffer);
		delete[] buffer;
	}
	return request;
}

HttpRequest parseHttpRequestEncoding(std::map<std::string, std::string>::iterator transferEncodingIt, std::istringstream &requestStream, HttpRequest &request)
{
	std::string transferEncodingValue = transferEncodingIt->second;
	std::string line;
	// Trim droite (espaces, \r, \n)
	transferEncodingValue.erase(transferEncodingValue.find_last_not_of(" \r\n") + 1);

	if (transferEncodingValue == "chunked")
	{
		std::string body;
		while (true)
		{
			if (!std::getline(requestStream, line))
				return setBadRequest(request);

			if (!line.empty() && line[line.size() - 1] == '\r')
				line.erase(line.size() - 1);

			// Trim possible espaces en début/fin (optionnel)
			line.erase(0, line.find_first_not_of(" \t"));
			line.erase(line.find_last_not_of(" \t") + 1);

			// Convertir taille chunk (hexadécimal)
			int chunkSize = std::strtol(line.c_str(), NULL, 16);
			if (chunkSize < 0)
				return setBadRequest(request);

			if (chunkSize == 0)
				break;

			// Lire le chunk
			std::vector<char> buffer(chunkSize);
			requestStream.read(&buffer[0], chunkSize);

			if (requestStream.gcount() != chunkSize)
				return setBadRequest(request);

			body.append(&buffer[0], chunkSize);

			// Lire la ligne CRLF après le chunk
			if (!std::getline(requestStream, line))
				return setBadRequest(request);

			if (!line.empty() && line != "\r")
				return setBadRequest(request);
		}
		request.body = body;
	}
	else
		return setBadRequest(request);
	return request;
}

HttpRequest parseHttpRequest(const std::string &rawRequest)
{
	std::istringstream requestStream(rawRequest);
	HttpRequest request;
	std::string line;

	if (!parseHeaderHttpRequest(requestStream, request, line))
		return request;

	// Vérification de la méthode HTTP
	if (request.method != "GET" && request.method != "POST" && request.method != "DELETE")
		return setBadRequest(request, 405, "Method Not Allowed");

	std::map<std::string, std::string>::iterator transferEncodingIt = request.headers.find("Transfer-Encoding");
	if (transferEncodingIt != request.headers.end())
		return parseHttpRequestEncoding(transferEncodingIt, requestStream, request);
	else if (request.method == "POST")
		return parseHttpRequestPost(requestStream, request);
	return request;
}
