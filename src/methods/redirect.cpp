#include "webserv.hpp"

void sendRedirectResponse(int fd, int code, const std::string &location)
{
	std::ostringstream oss;
	oss << "HTTP/1.1 " << code << " Moved\r\n";
	oss << "Location: " << location << "\r\n";
	oss << "Content-Length: 0\r\n\r\n";
	sendResponse(fd, oss.str());
}

void sendSimpleResponse(int fd, int code, const std::string &body)
{
	std::ostringstream oss;
	oss << "HTTP/1.1 " << code << " OK\r\n";
	oss << "Content-Length: " << body.size() << "\r\n";
	oss << "Content-Type: text/plain\r\n\r\n";
	oss << body;
	sendResponse(fd, oss.str());
}

bool isRedirection(const LocationConfig &location, int clientFd)
{
	if (location.getReturnCode() != 0)
	{
		int code = location.getReturnCode();
		const std::string &value = location.getReturnURI();

		if (code >= 300 && code < 400)
			sendRedirectResponse(clientFd, code, value);
		else
			sendSimpleResponse(clientFd, code, value);
		return true;
	}
	return false;
}