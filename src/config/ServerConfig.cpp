#include "../../includes/webserv.hpp"

MyServerConfig::MyServerConfig()
	: serverName(""), port(0), root(""), clientMaxBodySize(0) {}

MyServerConfig::~MyServerConfig() {}

MyServerConfig::MyServerConfig(const MyServerConfig &copy)
	: serverName(copy.serverName), port(copy.port), root(copy.root),
	clientMaxBodySize(copy.clientMaxBodySize),
	errorPages(copy.errorPages),
	  locations(copy.locations), ip(copy.ip) {}

MyServerConfig &MyServerConfig::operator=(const MyServerConfig &copy)
{
	if (this != &copy)
	{
		port = copy.port;
		serverName = copy.serverName;
		root = copy.root;
		clientMaxBodySize = copy.clientMaxBodySize;
		errorPages = copy.errorPages;
		locations = copy.locations;
		ip = copy.ip;
	}
	return *this;
}

int MyServerConfig::getPort() const { return port; }
std::string MyServerConfig::getName() const { return serverName; }
std::string MyServerConfig::getRoot() const { return root; }
int MyServerConfig::getClientMaxBodySize() const { return clientMaxBodySize; }
int MyServerConfig::getIndex() const { return index; }
std::string MyServerConfig::getIp() const {return this->ip; }
std::string MyServerConfig::getErrorPage(int code) const
{
	std::map<int, std::string>::const_iterator it = errorPages.find(code);
	if (it == errorPages.end())
	{
		static const std::string empty;
		return empty;
	}
	return it->second;
}

void MyServerConfig::setPort(int p) { port = p; }
void MyServerConfig::setName(const std::string &name) { serverName = name; }
void MyServerConfig::setRoot(const std::string &r) { root = r; }
void MyServerConfig::setClientMaxBodySize(int size) { clientMaxBodySize = size; }
void MyServerConfig::setIndex(size_t index) { this->index = index; }
void MyServerConfig::setIp(std::string ip) { this->ip = ip; }

void MyServerConfig::addErrorPage(int code, const std::string &path) { errorPages[code] = path; }
void MyServerConfig::addLocation(const LocationConfig &location) { locations.insert(location); }

const std::set<LocationConfig, LocationComparator> &MyServerConfig::getLocations() const
{
	return locations;
}
