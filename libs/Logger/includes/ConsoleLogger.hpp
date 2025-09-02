#ifndef CONSOLELOGGER_HPP
#define CONSOLELOGGER_HPP

#include "ILogger.hpp"
#include <iostream>
#include <ctime>
#include <sstream>

/**
 * @class ConsoleLogger
 * @brief A logger that outputs log messages to the console.
 * 
 * This class implements the ILogger interface and provides functionality to log messages
 * to the console with different severity levels (log, error, warning, info). Each message 
 * is prefixed with a timestamp (date and time).
 */
class ConsoleLogger : public ILogger {

	public:
		/**
		 * @brief Default constructor for the ConsoleLogger class.
		 * 
		 * This constructor initializes any necessary state for the ConsoleLogger class.
		 */
		ConsoleLogger();

		/**
		 * @brief Destructor for the ConsoleLogger class.
		 * 
		 * The destructor cleans up any resources used by the ConsoleLogger class.
		 */
		~ConsoleLogger();
		
		/**
		 * @brief Logs a general message to the console.
		 * 
		 * This method logs a message to the console, with an optional name and a timestamp.
		 * The log message will be prefixed with the current date and time.
		 * 
		 * @param message The message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void log(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs an error message to the console.
		 * 
		 * This method logs an error message to the console, with an optional name and a timestamp.
		 * The error message will be prefixed with the current date and time.
		 * 
		 * @param message The error message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void error(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs a warning message to the console.
		 * 
		 * This method logs a warning message to the console, with an optional name and a timestamp.
		 * The warning message will be prefixed with the current date and time.
		 * 
		 * @param message The warning message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void warning(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs an informational message to the console.
		 * 
		 * This method logs an informational message to the console, with an optional name and a timestamp.
		 * The info message will be prefixed with the current date and time.
		 * 
		 * @param message The info message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void info(const std::string& message, const std::string& name = "");
		
	private:
		/**
		 * @brief Copy constructor for the ConsoleLogger class.
		 * 
		 * The copy constructor is deleted to prevent copying of ConsoleLogger objects.
		 */
		ConsoleLogger(const ConsoleLogger& other);

		/**
		 * @brief Assignment operator for the ConsoleLogger class.
		 * 
		 * The assignment operator is deleted to prevent assignment of ConsoleLogger objects.
		 * 
		 * @param other Another ConsoleLogger object to copy from.
		 * @return A reference to the current ConsoleLogger object.
		 */
		ConsoleLogger& operator=(const ConsoleLogger& other);
		
		/**
		 * @brief Retrieves the current time as a string.
		 * 
		 * This method returns the current time in HH:MM:SS format.
		 * 
		 * @return A string representing the current time.
		 */
		std::string get_time(void);

		/**
		 * @brief Retrieves the current date as a string.
		 * 
		 * This method returns the current date in DD/MM/YYYY format.
		 * 
		 * @return A string representing the current date.
		 */
		std::string get_date(void);

		/**
		 * @brief Prints a log message with a specified color and type.
		 * 
		 * This method prints a log message to the console, optionally with a color, type (log, error, warning, info),
		 * and an associated name for the log entry.
		 * 
		 * @param color The color to use for the message output (for example, "red", "green").
		 * @param message The message to log.
		 * @param type The type of message ("log", "error", "warning", "info").
		 * @param name The name associated with the log entry (optional).
		 */
		void printMessage(const std::string &color, const std::string &message, const std::string &type, const std::string &name);

};

#endif // CONSOLELOGGER_HPP
