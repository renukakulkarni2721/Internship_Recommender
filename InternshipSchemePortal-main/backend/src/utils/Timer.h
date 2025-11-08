#pragma once

#include <chrono>
#include <string>

namespace utils
{

    /**
     * Simple RAII timer for performance measurement
     * Demonstrates: RAII pattern, operator overloading (<<)
     */
    class Timer
    {
    public:
        Timer(const std::string &name = "Timer")
            : name_(name), start_(std::chrono::high_resolution_clock::now()) {}

        ~Timer()
        {
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start_).count();
            // Auto-log on destruction
        }

        // Get elapsed time in milliseconds
        long long elapsed() const
        {
            auto now = std::chrono::high_resolution_clock::now();
            return std::chrono::duration_cast<std::chrono::milliseconds>(now - start_).count();
        }

        // Reset timer
        void reset()
        {
            start_ = std::chrono::high_resolution_clock::now();
        }

        const std::string &name() const { return name_; }

    private:
        std::string name_;
        std::chrono::high_resolution_clock::time_point start_;
    };

} // namespace utils
