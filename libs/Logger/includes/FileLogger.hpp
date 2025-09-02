#ifndef FILELOGGER_HPP
#define FILELOGGER_HPP

#include "ILogger.hpp"
#include <fstream>
#include <sys/stat.h>
#include <iostream>
#include <ctime>
#include <sstream>

#ifdef _WIN32
	#include <direct.h>
	#define MKDIR(dir) _mkdir(dir)
#else
	#define MKDIR(dir) mkdir(dir, 0777)
#endif

/**
 * @class FileLogger
 * @brief A logger that outputs log messages to a file.
 * 
 * This class implements the ILogger interface and provides functionality to log messages
 * to a file with different severity levels (log, error, warning, info). Each log message
 * is prefixed with a timestamp (date and time).
 */
class FileLogger : public ILogger {
	
	public:
		/**
		 * @brief Default constructor for the FileLogger class.
		 * 
		 * The constructor creates a new instance of FileLogger and prepares the necessary
		 * resources for logging messages to a file.
		 */
		FileLogger();

		/**
		 * @brief Destructor for the FileLogger class.
		 * 
		 * The destructor cleans up any resources used by the FileLogger class and ensures
		 * the file stream is properly closed.
		 */
		~FileLogger();

		/**
		 * @brief Logs a general message to the log file.
		 * 
		 * This method logs a message to the log file, with an optional name and a timestamp.
		 * The log message will be prefixed with the current date and time.
		 * 
		 * @param message The message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void log(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs an error message to the log file.
		 * 
		 * This method logs an error message to the log file, with an optional name and a timestamp.
		 * The error message will be prefixed with the current date and time.
		 * 
		 * @param message The error message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void error(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs a warning message to the log file.
		 * 
		 * This method logs a warning message to the log file, with an optional name and a timestamp.
		 * The warning message will be prefixed with the current date and time.
		 * 
		 * @param message The warning message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void warning(const std::string& message, const std::string& name = "");

		/**
		 * @brief Logs an informational message to the log file.
		 * 
		 * This method logs an informational message to the log file, with an optional name and a timestamp.
		 * The info message will be prefixed with the current date and time.
		 * 
		 * @param message The info message to log.
		 * @param name Optional name to associate with the log entry.
		 */
		void info(const std::string& message, const std::string& name = "");

	private:
		/**
		 * @brief Copy constructor for the FileLogger class.
		 * 
		 * The copy constructor is deleted to prevent copying of FileLogger objects.
		 */
		FileLogger(const FileLogger& other);

		/**
		 * @brief Assignment operator for the FileLogger class.
		 * 
		 * The assignment operator is deleted to prevent assignment of FileLogger objects.
		 * 
		 * @param other Another FileLogger object to copy from.
		 * @return A reference to the current FileLogger object.
		 */
		FileLogger& operator=(const FileLogger& other);

		/**
		 * @brief The file stream used to write log messages to a file.
		 * 
		 * This member holds the file stream that writes log messages to the log file.
		 */
		std::ofstream file;

		/**
		 * @brief The name of the log file.
		 * 
		 * This member holds the name of the log file to which messages will be written.
		 */
		std::string filename;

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
		 * @brief Logs a message to the file with a specified severity and optional name.
		 * 
		 * This method writes the log message to the file with the appropriate severity level 
		 * (log, error, warning, info) and includes the timestamp.
		 * 
		 * @param message The message to log.
		 * @param type The type of log message ("log", "error", "warning", "info").
		 * @param name The name associated with the log entry (optional).
		 */
		void logToFile(const std::string &message, const std::string &type, const std::string &name);

		/**
		 * @brief Converts a time_t value to a string representation.
		 * 
		 * This method converts the given `time_t` value to a string.
		 * 
		 * @param time The time_t value to convert.
		 * @return A string representing the time.
		 */
		std::string ConvertToString(std::time_t time);
};

#endif // FILELOGGER_HPP
