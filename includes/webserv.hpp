#ifndef WEBSERV_H
#define WEBSERV_H

#include "ServerConfig.hpp"
#include "LocationConfig.hpp"
#include "Config.hpp"
#include "ConsoleLogger.hpp"
#include "FileLogger.hpp"
#include "MultiLogger.hpp"
#include "http_request.hpp"
#include "http_response.hpp"

#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>  
#include <dirent.h>
#include <errno.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <set>
#include <stack>
#include <cstring>
#include <iomanip>
#include <cstdlib>
#include <csignal>
#include <sys/socket.h>

#include <sys/epoll.h>
#include <stdlib.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <algorithm>
#include <stdexcept>

extern MultiLogger *logger;

namespace RequestType
{
	enum RequestType
	{
		GET,
		POST,
		DELETE,
		UNKNOWN
	};
}

HttpResponse				GET(std::string path, HttpRequest &request, const LocationConfig &location);
HttpResponse				DELETE(std::string path, const LocationConfig &location);
HttpResponse				POST(HttpRequest &request,const MyServerConfig &server, const LocationConfig &location);
std::string					useRequest(HttpRequest &request, Config &config);
bool						initConfig(Config &config, std::string fileName = "config.conf");
RequestType::RequestType	requestType(const std::string &request);
std::string					getPath(const std::string &urlPath, const MyServerConfig &server, const LocationConfig &location, bool isErrorPage = false);
const LocationConfig		&getLocation(const std::string &path, const MyServerConfig &server);
void						handleSigint(int signum);
const MyServerConfig		*getServer(HttpRequest &request, Config &config);
std::string					trim(const std::string &str);
std::string					resolveTryFiles(const std::string &urlPath, const MyServerConfig &server, const LocationConfig &location);
bool						isRedirection(const LocationConfig &location, int clientFd);
void						sendErrorResponse(int client_fd, HttpRequest request, int code = 404, std::string reason = "Not Found");


bool						isCGIRequest(const HttpRequest &request);
void						executeCGIRequest(int client_fd, HttpRequest request, LocationConfig loc, const MyServerConfig &server);
void						sendResponse(int client_fd, std::string response);

#endif
