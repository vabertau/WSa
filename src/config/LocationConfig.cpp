#include "../../includes/webserv.hpp"

LocationConfig::LocationConfig()
	: path(""), index(""), autoindex(false), autoIndexDefined(false), clientMaxBodySize(0), alias(""), returnCode(0) {}

LocationConfig::LocationConfig(const std::string &path, const std::string &index, bool autoindex, bool autoIndexDefined,
							   size_t clientMaxBodySize, const std::set<std::string> &allowMethods,
							   const std::map<int, std::string> &errorPages, const std::set<std::string> &defaultFiles,
							   const std::map<std::string, std::string> &cgiHandler, const std::string &alias)
	: path(path), index(index), allowMethods(allowMethods), errorPages(errorPages),
	  defaultFiles(defaultFiles), cgiHandler(cgiHandler), autoindex(autoindex), autoIndexDefined(autoIndexDefined),
	  clientMaxBodySize(clientMaxBodySize), alias(alias) {}

LocationConfig::LocationConfig(const LocationConfig &copy)
	: path(copy.path), index(copy.index), allowMethods(copy.allowMethods),
	  errorPages(copy.errorPages), defaultFiles(copy.defaultFiles),
	  cgiHandler(copy.cgiHandler), autoindex(copy.autoindex),
	  autoIndexDefined(copy.autoIndexDefined),
	  clientMaxBodySize(copy.clientMaxBodySize),
	  alias(copy.alias), tryFiles(copy.tryFiles),
	  returnCode(copy.returnCode), returnURI(copy.returnURI),
	  uploadStore(copy.uploadStore) {}

LocationConfig::~LocationConfig() {}

LocationConfig &LocationConfig::operator=(const LocationConfig &copy)
{
	if (this != &copy)
	{
		path = copy.path;
		index = copy.index;
		allowMethods = copy.allowMethods;
		errorPages = copy.errorPages;
		defaultFiles = copy.defaultFiles;
		autoindex = copy.autoindex;
		autoIndexDefined = copy.autoIndexDefined;
		clientMaxBodySize = copy.clientMaxBodySize;
		alias = copy.alias;
		cgiHandler = copy.cgiHandler;
		tryFiles = copy.tryFiles;
		returnCode = copy.returnCode;
		returnURI = copy.returnURI;
		uploadStore = copy.uploadStore;
	}
	return *this;
}

const std::string &LocationConfig::getPath() const { return this->path; }
const std::string &LocationConfig::getIndex() const { return this->index; }
const std::set<std::string> &LocationConfig::getAllowMethods() const { return this->allowMethods; }
const std::map<int, std::string> &LocationConfig::getErrorPages() const { return this->errorPages; }
bool LocationConfig::getAutoindex() const { return this->autoindex; }
size_t LocationConfig::getClientMaxBodySize() const { return this->clientMaxBodySize; }
const std::set<std::string> LocationConfig::getDefaultFiles() const { return this->defaultFiles; }
const std::string &LocationConfig::getAlias() const { return this->alias; }
const std::vector<std::string> &LocationConfig::getTryFiles() const { return this->tryFiles; }
const std::string &LocationConfig::getReturnURI() const { return this->returnURI; }
const std::string &LocationConfig::getUploadStore() const { return this->uploadStore; }
int LocationConfig::getReturnCode() const { return this->returnCode; }
const std::set<std::string> &LocationConfig::getIndexFiles() const { return this->defaultFiles; }
const std::string &LocationConfig::getErrorPage(int code) const
{
	std::map<int, std::string>::const_iterator it = errorPages.find(code);
	if (it != errorPages.end())
		return it->second;
	static const std::string empty = "";
	return empty;
}

void LocationConfig::setPath(const std::string &p) { this->path = p; }
void LocationConfig::setIndex(const std::string &i) { this->index = i; }
void LocationConfig::addErrorPage(int code, const std::string path)
{
	this->errorPages[code] = path;
}

void LocationConfig::setAutoindex(bool a)
{
	this->autoIndexDefined = true;
	this->autoindex = a;
}
void LocationConfig::setClientMaxBodySize(size_t size) { this->clientMaxBodySize = size; }
void LocationConfig::addDefaultFile(std::string file) { this->defaultFiles.insert(file); }
void LocationConfig::addAllowMethod(const std::string &method) { this->allowMethods.insert(method); }
void LocationConfig::setAlias(const std::string &a) { this->alias = a; }
void LocationConfig::setTryFiles(const std::vector<std::string> &files) { this->tryFiles = files; }
void LocationConfig::setReturn(int code, const std::string uri)
{
	this->returnCode = code;
	this->returnURI = uri;
}
void LocationConfig::setUploadStore(const std::string uri) { this->uploadStore = uri; }

bool LocationConfig::isValidMethod(const std::string &method) const
{
	return this->allowMethods.count(method) > 0;
}

bool LocationConfig::getAutoindexOrDefault(bool defaultAutoindex) const
{
	if (this->autoIndexDefined == true)
		return this->autoindex;
	return defaultAutoindex;
}

bool LocationConfig::getAutoIndexIsDefined() const { return this->autoIndexDefined; }

void LocationConfig::setCgiHandler(const std::string &ext, const std::string &path)
{
	this->cgiHandler[ext] = path;
}

const std::string &LocationConfig::getCgiHandler(const std::string &cgi) const
{
	std::map<std::string, std::string>::const_iterator it = this->cgiHandler.find(cgi);
	if (it == this->cgiHandler.end())
	{
		static const std::string empty;
		return empty;
	}
	return it->second;
}

bool LocationConfig::isValidCgiHandler(const std::string &cgi) const
{
	return cgiHandler.find(cgi) != cgiHandler.end();
}