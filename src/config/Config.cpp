#include "../../includes/webserv.hpp"

Config::Config() {}
Config::~Config() {}
Config::Config(const Config &copy) : servers(copy.servers) {}

void	Config::addServer(MyServerConfig &server) {
	server.setIndex(servers.size());
	servers.push_back(server);
}

bool	Config::isValidServerID(int serverID) const {
	return serverID >= 0 && serverID < static_cast<int>(servers.size());
}

int	Config::getNumberServers() const {
	return servers.size();
}

const	MyServerConfig &Config::getServer(int serverID) const {
	if (!isValidServerID(serverID)) {
		throw std::out_of_range("Error: Server ID out of range!");
	}
	return servers[serverID];
}

int	Config::getServerPort(int serverID) const {
	return getServer(serverID).getPort();
}

std::string	Config::getServerName(int serverID) const {
	return getServer(serverID).getName();
}

std::string	Config::getServerRoot(int serverID) const {
	return getServer(serverID).getRoot();
}

size_t	Config::getServerIndex(int serverID) const {
	return getServer(serverID).getIndex();
}

std::set<LocationConfig, LocationComparator>	Config::getServerLocations(int serverID) const {
	return getServer(serverID).getLocations();
}
