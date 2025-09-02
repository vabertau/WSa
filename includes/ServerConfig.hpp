
#ifndef SERVER_CONFIG_HPP
#define SERVER_CONFIG_HPP

#include "./webserv.hpp"
#include "./LocationConfig.hpp"
#include <vector>

struct	LocationComparator {
	bool operator()(const LocationConfig &lhs, const LocationConfig &rhs) const {
		return true;
		(void)lhs;
		(void)rhs;
	}
};
class MyServerConfig {

	public:
		MyServerConfig();
		~MyServerConfig();
		MyServerConfig(const MyServerConfig &copy);
		MyServerConfig &operator=(const MyServerConfig &copy);

		int							getPort() const;
		std::string					getName() const;
		std::string					getRoot() const;
		int							getClientMaxBodySize() const;
		int							getIndex() const;
		std::string					getErrorPage(int code) const;
		std::string					getIp() const;

		void						setPort(int port);
		void						setName(const std::string &name);
		void						setRoot(const std::string &root);
		void						setClientMaxBodySize(int size);
		void						setIndex(size_t index);
		void						setIp(std::string ip);

		void						addErrorPage(int code, const std::string &path);

		void						addLocation(const LocationConfig &location);
		const std::set<LocationConfig, LocationComparator>&getLocations() const;
		bool						isValidMethod(const std::string &method) const;

		bool operator<(const LocationConfig &other) const {
			return true;
			(void)other;
		}

	private:
		std::string										serverName;
		int												port;
		std::string										root;
		int												clientMaxBodySize;
		size_t											index;
		
		std::map<int, std::string>						errorPages;
		std::set<LocationConfig, LocationComparator>	locations;
		std::string										ip;
	};

#endif