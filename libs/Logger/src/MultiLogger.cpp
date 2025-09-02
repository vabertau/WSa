#include "../includes/MultiLogger.hpp"

MultiLogger::MultiLogger() {}

MultiLogger::~MultiLogger() {
	for (size_t i = 0; i < loggers.size(); ++i)
		delete loggers[i];
}

MultiLogger::MultiLogger(const MultiLogger& other) {
	(void)other;
}

MultiLogger&	MultiLogger::operator=(const MultiLogger& other) {
	(void)other;
	return *this;
}

void	MultiLogger::addLogger(ILogger* logger) {
	if (logger)
		loggers.push_back(logger);
}

void	MultiLogger::log(const std::string& message, const std::string& name) {
	for (size_t i = 0; i < loggers.size(); ++i)
		loggers[i]->log(message, name);
}

void	MultiLogger::error(const std::string& message, const std::string& name) {
	for (size_t i = 0; i < loggers.size(); ++i)
		loggers[i]->error(message, name);
}

void	MultiLogger::warning(const std::string& message, const std::string& name) {
	for (size_t i = 0; i < loggers.size(); ++i)
		loggers[i]->warning(message, name);
}

void	MultiLogger::info(const std::string& message, const std::string& name) {
	for (size_t i = 0; i < loggers.size(); ++i)
		loggers[i]->info(message, name);
}
