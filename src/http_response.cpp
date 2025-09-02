#include "../includes/http_response.hpp"
#include <sstream>

// Implémentation de la fonction pour générer la réponse HTTP
std::string generateHttpResponse(const HttpResponse& response) {
    std::ostringstream responseStream;
    responseStream << response.httpVersion << " " << response.statusCode << " " << response.reasonPhrase << "\r\n";

    // Ajout des en-têtes
    for (std::map<std::string, std::string>::const_iterator it = response.headers.begin(); it != response.headers.end(); ++it) {
        responseStream << it->first << ": " << it->second << "\r\n";
    }

    responseStream << "\r\n"; // Séparation des en-têtes et du corps
    responseStream << response.body;

    return responseStream.str();
}

// Implémentation de la fonction pour gérer les erreurs POST
HttpResponse handlePostError(const std::string& errorType) {
    HttpResponse response;
    
    if (errorType == "missing_content_length") {
        response.httpVersion = "HTTP/1.1";
        response.statusCode = 411;
        response.reasonPhrase = "Length Required";
        response.headers["Content-Type"] = "text/plain";
        response.headers["Content-Length"] = "15";
        response.body = "Length Required";
    } else if (errorType == "payload_too_large") {
        response.httpVersion = "HTTP/1.1";
        response.statusCode = 413;
        response.reasonPhrase = "Payload Too Large";
        response.headers["Content-Type"] = "text/plain";
        response.headers["Content-Length"] = "18";
        response.body = "Payload Too Large";
    } else if (errorType == "bad_request") {
        response.httpVersion = "HTTP/1.1";
        response.statusCode = 400;
        response.reasonPhrase = "Bad Request";
        response.headers["Content-Type"] = "text/plain";
        response.headers["Content-Length"] = "11";
        response.body = "Bad Request";
    } else {
        response.httpVersion = "HTTP/1.1";
        response.statusCode = 500;
        response.reasonPhrase = "Internal Server Error";
        response.headers["Content-Type"] = "text/plain";
        response.headers["Content-Length"] = "21";
        response.body = "Internal Server Error";
    }

    return response;
}
