#ifndef SINGLETON_LOGGER_HPP
#define SINGLETON_LOGGER_HPP

#include <iostream> // For std::cerr (fallback if file logging fails)
#include <fstream>  // For std::ofstream
#include <string>   // For std::string
#include <mutex>    // For std::mutex, std::lock_guard
#include <chrono>   // For std::chrono::system_clock, std::time_t
#include <iomanip>  // For std::put_time
#include <ctime>    // For std::tm, std::localtime_r (POSIX), localtime_s (Windows)
#include <stdexcept> // For std::runtime_error
#include <sstream>

// Helper to get current timestamp as string
inline std::string getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    std::tm timeinfo;
#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&timeinfo, &in_time_t);
#else
    localtime_r(&in_time_t, &timeinfo); // POSIX compliant
#endif

    std::stringstream ss;
    ss << std::put_time(&timeinfo, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

class Logger {
public:
    // Deleted copy constructor and assignment operator
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    // Deleted move constructor and assignment operator
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    /**
     * @brief Gets the single instance of the Logger.
     * @return Reference to the Logger instance.
     */
    static Logger& getInstance() {
        // C++11 guarantees thread-safe initialization for static local variables.
        static Logger instance;
        return instance;
    }

    /**
     * @brief Initializes the logger with the specified log file path.
     * This must be called before any logging functions are used.
     * If called multiple times, only the first call that successfully sets a path will take effect.
     * @param logFilePath Path to the log file.
     */
    void init(const std::string& logFilePath) {
        std::lock_guard<std::mutex> lock(m_initMutex);
        if (!m_isInitialized || m_logFilePath.empty()) { // Allow init only once or if path wasn't set
            m_logFilePath = logFilePath;
            // Try opening the file once to ensure the path is valid/creatable
            std::ofstream testFile(m_logFilePath, std::ios::app);
            if (!testFile.is_open()) {
                m_logFilePath.clear(); // Clear path if it's bad
                std::cerr << "Logger Error: Failed to open/create log file at: " << logFilePath << ". Logging will be disabled." << std::endl;
                // Optionally, throw an exception here if initialization is critical
                // throw std::runtime_error("Failed to initialize logger with file path: " + logFilePath);
            } else {
                testFile << "[" << getCurrentTimestamp() << "] [SYSTEM] Logger initialized. Log file: " << m_logFilePath << std::endl;
                testFile.close();
                m_isInitialized = true;
            }
        } else {
             // Optionally log a warning if init is called again with a different path
            if (m_logFilePath != logFilePath) {
                 std::cerr << "Logger Warning: Attempted to re-initialize logger with a different path. Original path '"
                           << m_logFilePath << "' will be used." << std::endl;
            }
        }
    }

    /**
     * @brief Logs an error message.
     * @param who Integer identifier for the source of the log.
     * @param message The message to log.
     */
    void logError(int who, const std::string& message) {
        writeLog("ERROR", who, message);
    }

    /**
     * @brief Logs a general informational message.
     * @param who Integer identifier for the source of the log.
     * @param message The message to log.
     */
    void logGeneral(int who, const std::string& message) {
        writeLog("GENERAL", who, message);
    }

    /**
     * @brief Logs a success message.
     * @param who Integer identifier for the source of the log.
     * @param message The message to log.
     */
    void logSuccess(int who, const std::string& message) {
        writeLog("SUCCESS", who, message);
    }

private:
    // Private constructor to prevent instantiation
    Logger() : m_isInitialized(false) {}

    // Private destructor
    ~Logger() = default;

    void writeLog(const std::string& level, int who, const std::string& message) {
        if (!m_isInitialized || m_logFilePath.empty()) {
            std::cerr << "Logger not initialized or log file path not set. Dropping log: "
                      << "[" << level << "] [ID:" << who << "] " << message << std::endl;
            return;
        }

        std::lock_guard<std::mutex> lock(m_fileMutex); // Ensure thread-safe file access

        std::ofstream logFile(m_logFilePath, std::ios::app); // Open in append mode
        if (!logFile.is_open()) {
            std::cerr << "Logger Error: Failed to open log file '" << m_logFilePath << "' for appending."
                      << " Dropping log: [" << level << "] [ID:" << who << "] " << message << std::endl;
            return;
        }

        logFile << "[" << getCurrentTimestamp() << "] "
                << "[" << level << "] "
                << "[ID:" << who << "] "
                << message << std::endl; // std::endl also flushes

        logFile.close(); // Close the file immediately after writing
    }

    std::string m_logFilePath;
    bool m_isInitialized;
    std::mutex m_fileMutex; // Mutex for protecting file writes
    std::mutex m_initMutex; // Mutex for protecting initialization
};

// Example usage (can be put in a .cpp file or main function):
/*
#include "SingletonLogger.hpp" // Or just include this file directly if it's all-in-one
#include <thread>
#include <vector>

void logging_task(int id) {
    Logger::getInstance().logGeneral(id, "Thread started.");
    for (int i = 0; i < 3; ++i) {
        Logger::getInstance().logSuccess(id, "Task part " + std::to_string(i+1) + " completed.");
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    if (id % 2 == 0) {
        Logger::getInstance().logError(id, "Simulated error in an even ID thread.");
    }
    Logger::getInstance().logGeneral(id, "Thread finished.");
}

int main() {
    // --- IMPORTANT: Initialize the logger first ---
    Logger::getInstance().init("application.log");

    // Attempt to re-initialize (should ideally be ignored or warn)
    Logger::getInstance().init("another.log"); // Will warn or do nothing based on logic in init()

    Logger::getInstance().logGeneral(0, "Main application started.");
    Logger::getInstance().logSuccess(0, "System setup complete.");

    std::vector<std::thread> threads;
    for (int i = 1; i <= 3; ++i) {
        threads.emplace_back(logging_task, i);
    }

    for (auto& t : threads) {
        t.join();
    }

    Logger::getInstance().logError(0, "A simulated critical error before shutdown.");
    Logger::getInstance().logGeneral(0, "Main application shutting down.");

    return 0;
}
*/

#endif // SINGLETON_LOGGER_HPP