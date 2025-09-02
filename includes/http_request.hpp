#ifndef HTTP_REQUEST_HPP
#define HTTP_REQUEST_HPP

#include <string>
#include <map>
#include <stdexcept>

// Structure pour représenter une requête HTTP
struct HttpRequest {
    std::string method;
    std::string url;
    std::string httpVersion;
    std::map<std::string, std::string> headers;
    std::string body;
	std::string error;
	int			errorCode;
};

// Classe d'exception pour les erreurs de parsing des requêtes HTTP
struct HttpRequestError : public std::runtime_error {
    HttpRequestError(const std::string& message) : std::runtime_error(message) {}
};

// Déclaration de la fonction de parsing
HttpRequest parseHttpRequest(const std::string& rawRequest);

#endif // HTTP_REQUEST_HPP
