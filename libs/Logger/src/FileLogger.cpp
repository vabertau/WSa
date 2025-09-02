#include "../includes/FileLogger.hpp"

FileLogger::FileLogger() {
	const std::string	dir = "logs";
	struct stat			info;

	this->filename = "";
	if (stat(dir.c_str(), &info) != 0) {
		if (MKDIR(dir.c_str()) != 0) {
			std::cout << "[\033[30m" << this->get_date() << " " << this->get_time() << "\033[0m] [ LOGGER/\033[31mERROR \033[0m] \033[31mDirectory creation failed !\033[0m" << std::endl;
			return;
		}
	}

	this->filename = dir + "/" + ConvertToString(std::time(0)) + ".log";
	this->file.open(this->filename.c_str());
	if (!this->file)
		std::cout << "[\033[30m" << this->get_date() << " " << this->get_time() << "\033[0m] [ LOGGER/\033[31mERROR \033[0m] \033[31mUnable to open log file !\033[0m" << std::endl;
}

FileLogger::~FileLogger() {
	if (this->file.is_open())
		this->file.close();
}

FileLogger::FileLogger(const FileLogger& other) {
	(void)other;
}

FileLogger&	FileLogger::operator=(const FileLogger& other) {
	(void)other;
	return *this;
}

void	FileLogger::log(const std::string& message, const std::string& name) {
	this->logToFile(message, "LOG", name);
}

void	FileLogger::error(const std::string& message, const std::string& name) {
	this->logToFile(message, "ERROR", name);
}

void	FileLogger::warning(const std::string& message, const std::string& name) {
	this->logToFile(message, "WARNING", name);
}

void	FileLogger::info(const std::string& message, const std::string& name) {
	this->logToFile(message, "INFO", name);
}

void	FileLogger::logToFile(const std::string &message, const std::string &type, const std::string &name) {
	if (!this->file || !this->file.is_open())
		return;
	if (name != "")
		this->file << "[" << this->get_date() << " " << this->get_time() << "] [" << name << "/" << type << "] " << message << std::endl;
	else
		this->file << "[" << this->get_date() << " " << this->get_time() << "] [" << type << "] " << message << std::endl;
}

std::string FileLogger::get_time() {
	std::time_t			t = std::time(0);
	std::tm				*now = std::localtime(&t);
	std::string			time = "";
	std::ostringstream	oss;

	if (now->tm_hour < 10)
		time += "0";
	oss << now->tm_hour;
	time += oss.str() + ":";
	if (now->tm_min < 10)
		time += "0";
	oss.str("");
	oss << now->tm_min;
	time += oss.str() + ":";
	if (now->tm_sec < 10)
		time += "0";
	oss.str("");
	oss << now->tm_sec;
	time += oss.str();
	return time;
}

std::string FileLogger::get_date() {
	std::time_t			t = std::time(0);
	std::tm				*now = std::localtime(&t);
	std::string			date = "";
	std::ostringstream	oss;

	if (now->tm_mday < 10)
		date += "0";
	oss << now->tm_mday;
	date += oss.str() + "/";
	if (now->tm_mon + 1 < 10)
		date += "0";
	oss.str("");
	oss << (now->tm_mon + 1);
	date += oss.str() + "/";
	oss.str("");
	oss << (now->tm_year + 1900);
	date += oss.str();
	return date;
}

std::string FileLogger::ConvertToString(std::time_t t) {
	std::ostringstream	oss;

	oss << t; 
	return oss.str();
}