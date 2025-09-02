#ifndef HTTP_RESPONSE_HPP
#define HTTP_RESPONSE_HPP

#include <map>
#include <string>

// Définition de la structure HttpResponse
struct HttpResponse {
    std::string httpVersion;
    int statusCode;
    std::string reasonPhrase;
    std::map<std::string, std::string> headers;
    std::string body;
};

// Déclaration de la fonction pour générer la réponse HTTP
std::string generateHttpResponse(const HttpResponse& response);

// Déclaration de la fonction pour gérer les erreurs POST
HttpResponse handlePostError(const std::string& errorType);

#endif // HTTP_RESPONSE_HPP
