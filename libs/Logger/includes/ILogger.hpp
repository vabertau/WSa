#ifndef ILOGGER_HPP
#define ILOGGER_HPP

#include <string>

/**
 * @class ILogger
 * @brief An interface that defines logging functionality.
 * 
 * This interface declares methods for logging messages with different severity levels:
 * log, error, warning, and info. The logging system can be extended by implementing
 * this interface with concrete logger classes (e.g., FileLogger, ConsoleLogger).
 * 
 * @note All logging methods can optionally include a "name" to identify the source or
 * context of the log message. The default value for the "name" parameter is an empty string.
 */
class ILogger {

	public:
		/**
		 * @brief Virtual destructor for the ILogger interface.
		 * 
		 * Ensures that derived classes can properly clean up resources when they are destroyed.
		 */
		virtual ~ILogger() {}

		/**
		 * @brief Logs a general message.
		 * 
		 * This method logs a general message with a severity level of "log". The message
		 * is optionally prefixed with a name to provide additional context.
		 * 
		 * @param message The message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		virtual void log(const std::string& message, const std::string& name = "") = 0;

		/**
		 * @brief Logs an error message.
		 * 
		 * This method logs an error message, typically with a severity level of "error". 
		 * It can optionally include a name to provide additional context.
		 * 
		 * @param message The error message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		virtual void error(const std::string& message, const std::string& name = "") = 0;

		/**
		 * @brief Logs a warning message.
		 * 
		 * This method logs a warning message, typically with a severity level of "warning". 
		 * It can optionally include a name to provide additional context.
		 * 
		 * @param message The warning message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		virtual void warning(const std::string& message, const std::string& name = "") = 0;

		/**
		 * @brief Logs an informational message.
		 * 
		 * This method logs an informational message, typically with a severity level of "info". 
		 * It can optionally include a name to provide additional context.
		 * 
		 * @param message The informational message to log.
		 * @param name Optional name to associate with the log entry (default is an empty string).
		 */
		virtual void info(const std::string& message, const std::string& name = "") = 0;
};

#endif // ILOGGER_HPP
