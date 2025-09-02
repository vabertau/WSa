#ifndef LOCATION_CONFIG_HPP
#define LOCATION_CONFIG_HPP

#include "./webserv.hpp"
#include <vector>
#include <map>
#include <set>
#include <string>

class LocationConfig {
	public:
		LocationConfig();
		LocationConfig(const std::string &path, const std::string &index, bool autoindex, bool autoIndexDefined,
			size_t clientMaxBodySize, const std::set<std::string> &allowMethods = std::set<std::string>(),
			const std::map<int, std::string> &errorPages = std::map<int, std::string>(),
			const std::set<std::string> &defaultFiles = std::set<std::string>(),
			const std::map<std::string, std::string> &cgiHandler = std::map<std::string, std::string>(),
			const std::string &alias = std::string());
		LocationConfig(const LocationConfig &copy);
		~LocationConfig();

		LocationConfig &operator=(const LocationConfig &copy);

		const	std::string &getPath() const;
		const	std::string &getIndex() const;
		const	std::set<std::string> &getAllowMethods() const;
		const	std::map<int, std::string> &getErrorPages() const;
		bool	getAutoindex() const;
		size_t	getClientMaxBodySize() const;
		const	std::set<std::string> getDefaultFiles() const;
		const	std::string &getAlias() const;
		const	std::string &getErrorPage(int code) const;
		const	std::string &getCgiHandler(const std::string &cgi) const;
		const	std::vector<std::string>& getTryFiles() const;
		const	std::string &getReturnURI() const;
		const	std::string &getUploadStore() const;
		const	std::set<std::string> &getIndexFiles() const;
		int 	getReturnCode() const;

		void	setPath(const std::string &path);
		void	setIndex(const std::string &index);

		void	setAutoindex(bool autoindex);
		void	setClientMaxBodySize(size_t size);
		void	setAlias(const std::string &alias);
		void	addAllowMethod(const std::string &method);
		void	addDefaultFile(std::string file);
		void	addErrorPage(int code, const std::string path);
		void	setCgiHandler(const std::string &cgi, const std::string &path);
		void	setTryFiles(const std::vector<std::string>& files);
		void	setReturn(int code, const std::string uri);
		void	setUploadStore(const std::string uri);

		bool	isValidMethod(const std::string &method) const;
		bool	isValidCgiHandler(const std::string &cgi) const;
		bool	getAutoindexOrDefault(bool defaultAutoindex) const;
		bool	getAutoIndexIsDefined() const;


	private:
		std::string					path;
		std::string					index;
		std::set<std::string>		allowMethods;
		std::map<int, std::string>	errorPages;
		std::set<std::string>		defaultFiles;
		std::map<std::string, std::string> cgiHandler;
		bool						autoindex;
		bool						autoIndexDefined;
		size_t						clientMaxBodySize;
		std::string					alias;
		std::string					root;
		std::vector<std::string>	tryFiles;
		int							returnCode;
		std::string					returnURI;
		std::string					uploadStore;
		bool						autoindexIsDefined() const { return this->autoindex; }
		bool						indexFilesAreDefined() const { return !this->defaultFiles.empty(); }
};

#endif
