#include "webserv.hpp"

void sendResponse(int client_fd, std::string response)
{
	ssize_t total_sent = 0;
	while (total_sent < (ssize_t)response.size())
	{
		ssize_t sent = send(client_fd, response.c_str() + total_sent, response.size() - total_sent, 0);
		if (sent <= 0)
		{
			if (errno == EAGAIN || errno == EWOULDBLOCK)
				break;
			close(client_fd);
			break;
		}
		total_sent += sent;
	}
}

void sendErrorResponse(int client_fd, HttpRequest request, int code, std::string reason)
{
	HttpResponse error;
	error.statusCode = code;
	error.reasonPhrase = reason;
	error.httpVersion = request.httpVersion;
	error.headers["Content-Type"] = "text/plain";
	error.body = request.error;
	std::string response_str = generateHttpResponse(error);
	sendResponse(client_fd, response_str);
}