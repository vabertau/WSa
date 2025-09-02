#ifndef MULTILOGGER_HPP
#define MULTILOGGER_HPP

#include "ILogger.hpp"
#include <vector>

/**
 * @class MultiLogger
 * @brief A logger that delegates logging to multiple logger instances.
 * 
 * This class implements the ILogger interface and allows logging messages to multiple 
 * logger instances (e.g., a combination of console, file, etc.). The MultiLogger class
 * holds a list of logger objects and forwards log messages to each one. This class allows 
 * for flexible logging configurations where multiple logging outputs can be handled simultaneously.
 */
class MultiLogger : public ILogger {
	
	public:
		/**
		 * @brief Default constructor for the MultiLogger class.
		 * 
		 * Initializes an empty list of logger objects. The MultiLogger will delegate
		 * logging to the loggers added via the `addLogger` method.
		 */
		MultiLogger();

		/**
		 * @brief Destructor for the MultiLogger class.
		 * 
		 * Cleans up any resources used by the MultiLogger. In this case, it does not need to 
		 * delete the logger instances themselves, as they are owned by the user.
		 */
		~MultiLogger();

		/**
		 * @brief Adds a logger instance to the MultiLogger.
		 * 
		 * This method allows you to add a logger (e.g., ConsoleLogger, FileLogger) to the 
		 * MultiLogger instance. Once added, this logger will receive all log messages 
		 * forwarded by the MultiLogger.
		 * 
		 * @param logger A pointer to an ILogger instance (e.g., ConsoleLogger, FileLogger).
		 */
		void addLogger(ILogger* logger);

		/**
		 * @brief Logs a general message to all added loggers.
		 * 
		 * This method forwards the log message to all loggers that have been added to the 
		 * MultiLogger. Each logger will handle the message according to its own implementation.
		 * 
		 * @param message The message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		void log(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs an error message to all added loggers.
		 * 
		 * This method forwards an error message to all loggers that have been added to the 
		 * MultiLogger. Each logger will handle the error message according to its own implementation.
		 * 
		 * @param message The error message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		void error(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs a warning message to all added loggers.
		 * 
		 * This method forwards a warning message to all loggers that have been added to the 
		 * MultiLogger. Each logger will handle the warning message according to its own implementation.
		 * 
		 * @param message The warning message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		void warning(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs an informational message to all added loggers.
		 * 
		 * This method forwards an informational message to all loggers that have been added to the 
		 * MultiLogger. Each logger will handle the informational message according to its own implementation.
		 * 
		 * @param message The informational message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		void info(const std::string& message, const std::string& name = "");

	private:
		/**
		 * @brief Copy constructor for the MultiLogger class.
		 * 
		 * The copy constructor is deleted to prevent copying of MultiLogger objects.
		 */
		MultiLogger(const MultiLogger& other);

		/**
		 * @brief Assignment operator for the MultiLogger class.
		 * 
		 * The assignment operator is deleted to prevent assignment of MultiLogger objects.
		 * 
		 * @param other Another MultiLogger object to copy from.
		 * @return A reference to the current MultiLogger object.
		 */
		MultiLogger& operator=(const MultiLogger& other);

		/**
		 * @brief List of logger instances that will handle log messages.
		 * 
		 * This member holds a list of ILogger objects (loggers) to which the MultiLogger
		 * will delegate the logging messages. Each logger added to this list will receive 
		 * the log message.
		 */
		std::vector<ILogger*> loggers;
};

#endif // MULTILOGGER_HPP
