#pragma once

#include <iostream>
#include <fstream>
#include <mutex>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace utils
{

    /**
     * Simple thread-safe logger class
     * Demonstrates: Singleton pattern, encapsulation, RAII
     */
    class Logger
    {
    public:
        enum Level
        {
            DEBUG,
            INFO,
            WARNING,
            LOG_ERROR
        };

        // Singleton accessor
        static Logger &getInstance()
        {
            static Logger instance;
            return instance;
        }

        // Delete copy/move constructors (singleton)
        Logger(const Logger &) = delete;
        Logger &operator=(const Logger &) = delete;
        Logger(Logger &&) = delete;
        Logger &operator=(Logger &&) = delete;

        void setLevel(Level level)
        {
            std::lock_guard<std::mutex> lock(mutex_);
            level_ = level;
        }

        void setLogFile(const std::string &filename)
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (file_.is_open())
            {
                file_.close();
            }
            file_.open(filename, std::ios::app);
        }

        void debug(const std::string &msg) { log(Level::DEBUG, msg); }
        void info(const std::string &msg) { log(Level::INFO, msg); }
        void warning(const std::string &msg) { log(Level::WARNING, msg); }
        void error(const std::string &msg) { log(Level::LOG_ERROR, msg); }

    private:
        Logger() : level_(Level::INFO) {}

        ~Logger()
        {
            if (file_.is_open())
            {
                file_.close();
            }
        }

        void log(Level level, const std::string &msg)
        {
            if (level < level_)
                return;

            std::lock_guard<std::mutex> lock(mutex_);

            auto now = std::chrono::system_clock::now();
            auto time = std::chrono::system_clock::to_time_t(now);

            std::stringstream ss;
            ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
            ss << " [" << levelToString(level) << "] " << msg;

            std::string logLine = ss.str();
            std::cout << logLine << std::endl;

            if (file_.is_open())
            {
                file_ << logLine << std::endl;
                file_.flush();
            }
        }

        static std::string levelToString(Level level)
        {
            switch (level)
            {
            case Level::DEBUG:
                return "DEBUG";
            case Level::INFO:
                return "INFO";
            case Level::WARNING:
                return "WARN";
            case Level::ERROR:
                return "ERROR";
            default:
                return "UNKNOWN";
            }
        }

        Level level_;
        std::ofstream file_;
        std::mutex mutex_;
    };

} // namespace utils
