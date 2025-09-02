#include "webserv.hpp"

bool reportError(const std::string &file, int lineNum, const std::string &message)
{
	std::cerr << "[emerg] " << file << ":" << lineNum << ": " << message << std::endl;
	return false;
}

std::string trim(const std::string &str)
{
	size_t start = str.find_first_not_of(" \t\r\n");
	size_t end = str.find_last_not_of(" \t\r\n");
	if (start == std::string::npos || end == std::string::npos)
		return "";
	return str.substr(start, end - start + 1);
}

std::vector<std::string> split(const std::string &line)
{
	std::istringstream iss(line);
	std::vector<std::string> tokens;
	std::string token;
	while (iss >> token)
		tokens.push_back(token);
	return tokens;
}

size_t parseSize(const std::string &str)
{
	size_t mult = 1;
	std::string num = str;
	if (!str.empty() && str[str.size() - 1] == 'M')
	{
		mult = 1024 * 1024;
		num = str.substr(0, str.size() - 1);
	}
	std::istringstream ss(num);
	size_t result = 0;
	if (!(ss >> result) || !ss.eof())
		return 0;
	return result * mult;
}

std::string getExtensionFromPath(const std::string &path)
{
	size_t lastSlash = path.find_last_of('/');
	std::string filename = (lastSlash != std::string::npos) ? path.substr(lastSlash + 1) : path;

	size_t dot = filename.find_last_of('.');
	if (dot != std::string::npos && dot + 1 < filename.length())
		return filename.substr(dot + 1);
	return "";
}

bool processServerLine(MyServerConfig *currentServer, const std::vector<std::string> &tokens)
{
	if (!currentServer || tokens.empty())
		return false;

	const std::string &key = tokens[0];

	if (key == "root")
	{
		if (tokens.size() != 2)
			return false;
		currentServer->setRoot(tokens[1]);
	}
	else if (key == "listen")
	{
		if (tokens.size() != 2)
			return false;

		char *endptr = NULL;
		long port = strtol(tokens[1].c_str(), &endptr, 10);
		if (*endptr != '\0' || port <= 0 || port > 65535)
			return false;
		currentServer->setPort(static_cast<int>(port));
	}
	else if (key == "host")
	{
		if (tokens.size() != 2)
			return false;
		currentServer->setIp(tokens[1]);
	}
	else if (key == "server_name")
	{
		if (tokens.size() != 2)
			return false;
		currentServer->setName(tokens[1]);
	}
	else if (key == "error_page")
	{
		if (tokens.size() != 3)
			return false;

		char *endptr = NULL;
		int code = strtol(tokens[1].c_str(), &endptr, 10);
		if (*endptr != '\0' || code < 100 || code > 599)
			return false;

		currentServer->addErrorPage(code, tokens[2]);
	}
	else if (key == "client_max_body_size")
	{
		if (tokens.size() != 2)
			return false;

		size_t size = parseSize(tokens[1]);
		currentServer->setClientMaxBodySize(size);
	}
	else
		return false;
	return true;
}

bool processLocationLine(LocationConfig *currentLocation, MyServerConfig *currentServer, const std::vector<std::string> &tokens)
{
	if (tokens.empty())
		return true;

	const std::string key = tokens[0];

	if (key == "root")
	{
		if (tokens.size() != 2)
			return false;
		currentLocation->setAlias(tokens[1]);
	}
	else if (key == "allowed_methods")
	{
		if (tokens.size() < 2)
			return false;
		for (size_t i = 1; i < tokens.size(); ++i)
			currentLocation->addAllowMethod(tokens[i]);
	}
	else if (key == "upload_store")
	{
		if (tokens.size() != 2 || !currentServer)
			return false;
		currentLocation->setUploadStore(tokens[1]);
	}
	else if (key == "autoindex")
	{
		if (tokens.size() != 2)
			return false;
		currentLocation->setAutoindex(tokens[1] == "on");
	}
	else if (key == "index")
	{
		if (tokens.size() < 2)
			return false;
		for (size_t i = 1; i < tokens.size(); ++i)
			currentLocation->addDefaultFile(tokens[i]);
	}
	else if (key == "cgi_pass")
	{
		if (tokens.size() != 2)
			return false;
		std::string ext = getExtensionFromPath(currentLocation->getPath());
		currentLocation->setCgiHandler(ext, tokens[1]);
	}
	else if (key == "error_page")
	{
		if (tokens.size() != 3)
			return false;
		int code = atoi(tokens[1].c_str());
		if (code <= 0)
			return false;
		currentLocation->addErrorPage(code, tokens[2]);
	}
	else if (key == "client_max_body_size")
	{
		if (tokens.size() != 2)
			return false;
		size_t size = parseSize(tokens[1]);
		if (size == 0 && tokens[1] != "0")
			return false;
		currentLocation->setClientMaxBodySize(size);
	}
	else if (key == "try_files")
	{
		if (tokens.size() < 2)
			return false;
		std::vector<std::string> tryFilesVec;
		for (size_t i = 1; i < tokens.size(); ++i)
			tryFilesVec.push_back(tokens[i]);
		currentLocation->setTryFiles(tryFilesVec);
	}
	else if (key == "return")
	{
		if (tokens.size() < 2 || tokens.size() > 3)
			return false;

		int code = atoi(tokens[1].c_str());
		if (code < 100 || code > 599)
			return false;
		currentLocation->setReturn(code, tokens.size() == 3 ? tokens[2] : "");
	}
	else
		return false;
	return true;
}

bool handleBlockEnd(std::stack<std::string> &blockStack, MyServerConfig *&currentServer, LocationConfig *&currentLocation, Config &config)
{
	if (blockStack.empty())
		return false;

	std::string scope = blockStack.top();
	blockStack.pop();
	if (scope == "location" && currentServer && currentLocation)
	{
		currentServer->addLocation(*currentLocation);
		if (currentLocation)
			delete currentLocation;
		currentLocation = NULL;
	}
	else if (scope == "server" && currentServer)
	{
		config.addServer(*currentServer);
		if (currentServer)
			delete currentServer;
		currentServer = NULL;
	}
	return true;
}

bool handleBlockStart(const std::string &line, std::stack<std::string> &blockStack, MyServerConfig *&currentServer, LocationConfig *&currentLocation)
{
	if (line == "server {")
	{
		blockStack.push("server");
		currentServer = new MyServerConfig();
		return true;
	}
	if (line.substr(0, 8) == "location")
	{
		std::vector<std::string> tokens = split(line);
		if (!tokens.empty() && tokens.back() == "{")
			tokens.pop_back();
		if (tokens.size() >= 2)
		{
			currentLocation = new LocationConfig();
			currentLocation->setPath(tokens[1]);
			blockStack.push("location");
			return true;
		}
	}
	return false;
}

bool initConfig(Config &config, const std::string fileName)
{
	std::ifstream file(fileName.c_str());
	if (!file.is_open())
		return reportError(fileName, 0, "failed to open config file");

	std::string line;
	std::stack<std::string> blockStack;
	MyServerConfig *currentServer = NULL;
	LocationConfig *currentLocation = NULL;
	int lineNum = 0;

	while (std::getline(file, line))
	{
		++lineNum;
		line = trim(line);

		if (line.empty() || line[0] == '#')
			continue;

		if (line[line.size() - 1] == ';')
			line = line.substr(0, line.size() - 1);

		if (handleBlockStart(line, blockStack, currentServer, currentLocation))
			continue;

		if (line == "}")
		{
			if (!handleBlockEnd(blockStack, currentServer, currentLocation, config))
				return reportError(fileName, lineNum, "unexpected '}'");
			continue;
		}

		std::vector<std::string> tokens = split(line);
		if (tokens.empty())
			continue;

		bool result = false;
		std::string currentBlock = blockStack.empty() ? "" : blockStack.top();

		if (currentBlock == "location" && currentLocation)
			result = processLocationLine(currentLocation, currentServer, tokens);
		else if (currentBlock == "server" && currentServer)
			result = processServerLine(currentServer, tokens);
		if (!result)
			return reportError(fileName, lineNum, "invalid directive or syntax: '" + line + "'");
	}

	if (!blockStack.empty())
		return reportError(fileName, lineNum, "unexpected end of file: missing '}' to close block '" + blockStack.top() + "'");

	if (currentLocation)
		delete currentLocation;
	if (currentServer)
		delete currentServer;

	return true;
}
