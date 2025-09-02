
#ifndef CONFIG_HPP
#define CONFIG_HPP

#include "./webserv.hpp"
#include <vector>

class Config {
	public:
		Config();
		~Config();
		Config(const Config &copy);

		void								addServer(MyServerConfig &server);
		int									getNumberServers() const;
		int									getServerPort(int serverID) const;
		std::string							getServerName(int serverID) const;
		std::string							getServerRoot(int serverID) const;
		size_t								getServerIndex(int serverID) const;
		std::set<LocationConfig, LocationComparator>			getServerLocations(int serverID) const;
		const MyServerConfig				&getServer(int serverID) const;

	private:
		std::vector<MyServerConfig>	servers;

		bool				isValidServerID(int serverID) const;
};

#endif