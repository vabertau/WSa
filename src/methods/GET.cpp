#include "../../includes/webserv.hpp"
#include <algorithm>

bool isDirectory(const std::string &path)
{
	struct stat info;

	if (stat(path.c_str(), &info) != 0)
		return false;
	return S_ISDIR(info.st_mode);
}

std::string GETIndexFile(std::vector<std::string> &directoryFiles, const std::string &path, const LocationConfig &location)
{
	std::set<std::string> indexFiles = location.getIndexFiles();

	if (!indexFiles.empty())
	{
		for (std::set<std::string>::iterator it = indexFiles.begin(); it != indexFiles.end(); ++it)
		{
			if (std::find(directoryFiles.begin(), directoryFiles.end(), *it) != directoryFiles.end())
			{
				std::string fullPath = path;
				if (!path.empty() && path[path.size() - 1] != '/')
					fullPath += '/';
				fullPath += *it;

				std::ifstream fileStream(fullPath.c_str());
				if (fileStream.is_open())
				{
					std::vector<char> buffer((std::istreambuf_iterator<char>(fileStream)), std::istreambuf_iterator<char>());
					fileStream.close();
					logger->info("Serving index file: " + *it, "GETIndexFile");
					return std::string(buffer.begin(), buffer.end());
				}
				else
					logger->error("Index file listed but not readable: " + fullPath);
			}
		}
	}
	return "";
}

std::string urlEncode(const std::string &value)
{
	std::ostringstream escaped;

	escaped.fill('0');
	for (std::string::const_iterator it = value.begin(); it != value.end(); ++it)
	{
		unsigned char c = static_cast<unsigned char>(*it);

		if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
			(c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~')
			escaped << c;
		else
		{
			escaped << '%' << std::hex << std::uppercase;
			escaped << std::setw(2) << int(c);
			escaped << std::nouppercase << std::dec;
		}
	}
	return escaped.str();
}

std::string GETAllFile(const std::vector<std::string> &directoryFiles, const HttpRequest &request, std::string path)
{
	std::stringstream buffer;
	std::string baseUrl = request.url;

	if (!baseUrl.empty() && baseUrl[baseUrl.size() - 1] != '/')
		baseUrl += '/';
	buffer << "<html><body><h1>Index of " << request.url << "</h1><hr><pre>";
	for (std::vector<std::string>::const_iterator it = directoryFiles.begin(); it != directoryFiles.end(); ++it)
	{
		std::string fileName = *it;
		std::string filePath = path + fileName;
		if (isDirectory(filePath))
			buffer << "<a href=\"" << baseUrl << urlEncode(fileName) << "/" << "\">" << fileName << "/</a><br>";
		else
			buffer << "<a href=\"" << baseUrl << urlEncode(fileName) << "\">" << fileName << "</a><br>";
	}

	buffer << "</pre><hr></body></html>";
	return buffer.str();
}

HttpResponse GETFolder(HttpRequest &request, std::string path, const LocationConfig &location, HttpResponse &response)
{
	DIR							*dir;
	struct dirent				*ent;
	std::vector<std::string>	directoryFiles;
	std::string					indexFile;

	if (path.empty() || path[path.size() - 1] != '/')
	{
		logger->error("Path is empty or does not end with a '/'", "GET");
		response.statusCode = 404;
		response.reasonPhrase = "Not Found";
		return response;
	}
	if (location.getPath().empty() || !location.isValidMethod("GET"))
	{
		logger->error("Method not allowed", "GET");
		response.statusCode = 405;
		response.reasonPhrase = "Method Not Allowed";
		return response;
	}
	if ((dir = opendir(path.c_str())) != NULL)
	{
		while ((ent = readdir(dir)) != NULL)
		{
			if (ent->d_name[0] != '.')
				directoryFiles.push_back(ent->d_name);
		}
		closedir(dir);
		indexFile = GETIndexFile(directoryFiles, path, location);
		if (!indexFile.empty())
		{
			logger->info("Index file found", "GETFOLDER");
			response.body = indexFile;
			response.statusCode = 200;
			response.reasonPhrase = "OK";
			return response;
		}
		if (!location.getAutoIndexIsDefined() || !location.getAutoindex())
		{
			response.statusCode = 403;
			response.reasonPhrase = "Forbidden";
			return response;
		}
		response.body = GETAllFile(directoryFiles, request, path);
		response.statusCode = 200;
		response.reasonPhrase = "OK";
		return response;
	}
	logger->error("Directory not found", "GET");
	response.statusCode = 404;
	response.reasonPhrase = "Not Found";
	return response;
}

HttpResponse GET(std::string path, HttpRequest &request, const LocationConfig &location)
{
	HttpResponse response;

	if (isDirectory(path))
		return GETFolder(request, path, location, response);
	if (location.getPath().empty() || !location.isValidMethod("GET"))
	{
		logger->error("Method not allowed", "GET");
		response.statusCode = 405;
		response.reasonPhrase = "Method Not Allowed";
		return response;
	}
	std::ifstream file(path.c_str(), std::ios::binary);
	if (!file.is_open())
	{
		logger->error("File not found", "GET");
		response.statusCode = 404;
		response.reasonPhrase = "Not Found";
		return response;
	}
	std::vector<char> buffer((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
	file.close();
	logger->info("File found", "GET");
	response.body = std::string(buffer.begin(), buffer.end());
	response.statusCode = 200;
	response.reasonPhrase = "OK";
	return response;
}
