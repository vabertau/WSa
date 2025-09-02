#include "../includes/ConsoleLogger.hpp"

ConsoleLogger::ConsoleLogger() {}
ConsoleLogger::~ConsoleLogger() {}

ConsoleLogger::ConsoleLogger(const ConsoleLogger& other) {
	(void)other;
}

ConsoleLogger&	ConsoleLogger::operator=(const ConsoleLogger& other) {
	(void)other;
	return *this;
}

void	ConsoleLogger::log(const std::string& message, const std::string& name) {
	this->printMessage("\033[32m", message, "LOG", name);
}

void	ConsoleLogger::error(const std::string& message, const std::string& name) {
	this->printMessage("\033[31m", message, "ERROR", name);
}

void	ConsoleLogger::warning(const std::string& message, const std::string& name) {
	this->printMessage("\033[33m", message, "WARNING", name);
}

void	ConsoleLogger::info(const std::string& message, const std::string& name) {
	this->printMessage("\033[36m", message, "INFO", name);
}

void	ConsoleLogger::printMessage(const std::string &color, const std::string &message, const std::string &type, const std::string &name) {
	if (name != "")
		std::cout << "[\033[30m" << this->get_date() << " " << this->get_time() << "\033[0m] [\033[30m" << name << "\033[0m/" << color << type << "\033[0m] " << color << message << "\033[0m" << std::endl;
	else
		std::cout << "[\033[30m" << this->get_date() << " " << this->get_time() << "\033[0m] [" << color << type << "\033[0m] " << color << message << "\033[0m" << std::endl;
}

std::string ConsoleLogger::get_time() {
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

std::string ConsoleLogger::get_date() {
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

