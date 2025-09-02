#include "../../includes/webserv.hpp"

int deleteDirectoryRecursively(const std::string &path)
{
	DIR *dir = opendir(path.c_str());
	struct dirent *entry;

	if (!dir)
		return -1;
	while ((entry = readdir(dir)))
	{
		std::string name = entry->d_name;
		if (name == "." || name == "..")
			continue;

		std::string	fullPath = path + "/" + name;
		struct stat	entryInfo;

		if (stat(fullPath.c_str(), &entryInfo) == 0)
		{
			if (S_ISDIR(entryInfo.st_mode))
			{
				if (deleteDirectoryRecursively(fullPath) != 0)
				{
					closedir(dir);
					return -1;
				}
			}
			else
			{
				if (remove(fullPath.c_str()) != 0)
				{
					closedir(dir);
					return -1;
				}
			}
		}
	}
	closedir(dir);
	return rmdir(path.c_str());
}

HttpResponse DELETE(std::string path, const LocationConfig &location)
{
	HttpResponse response;
	struct stat info;

	if (location.getPath().empty() || !location.isValidMethod("DELETE"))
	{
		logger->error("Method not allowed", "DELETE");
		response.statusCode = 405;
		response.reasonPhrase = "Method Not Allowed";
		return response;
	}
	if (stat(path.c_str(), &info) != 0)
	{
		logger->error("File not found", "DELETE");
		response.statusCode = 404;
		response.reasonPhrase = "Not Found";
		return response;
	}
	if (S_ISDIR(info.st_mode))
	{
		if (path.empty() || path[path.size() - 1] != '/')
		{
			logger->error("Path is empty or does not end with a '/'", "DELETE");
			response.statusCode = 404;
			response.reasonPhrase = "Not Found";
			return response;
		}
		if (deleteDirectoryRecursively(path) != 0)
		{
			logger->error("Failed to delete '" + path + "': " + std::string(std::strerror(errno)), "DELETE");
			if (errno == ENOTEMPTY || errno == ENOENT)
			{
				response.statusCode = 404;
				response.reasonPhrase = "Not Found";
			}
			else if (errno == EACCES)
			{
				response.statusCode = 403;
				response.reasonPhrase = "Forbidden";
			}
			else
			{
				response.statusCode = 500;
				response.reasonPhrase = "Internal Server Error";
			}
			return response;
		}
	}
	else
	{
		if (remove(path.c_str()) != 0)
		{
			logger->error("Failed to delete '" + path + "': " + std::string(std::strerror(errno)), "DELETE");
			if (errno == ENOTEMPTY || errno == ENOENT)
			{
				response.statusCode = 404;
				response.reasonPhrase = "Not Found";
			}
			else if (errno == EACCES)
			{
				response.statusCode = 403;
				response.reasonPhrase = "Forbidden";
			}
			else
			{
				response.statusCode = 500;
				response.reasonPhrase = "Internal Server Error";
			}
			return response;
		}
	}
	logger->info("Deleted '" + path + "'", "DELETE");
	response.statusCode = 200;
	response.reasonPhrase = "OK";
	return response;
}
