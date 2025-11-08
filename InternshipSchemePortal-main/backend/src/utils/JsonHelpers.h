#pragma once

#include "../third_party/json.hpp"
#include <vector>
#include <string>
#include <sstream>

namespace utils
{

    using json = nlohmann::json;

    /**
     * Helper functions for JSON manipulation
     * Demonstrates: Function templates, function overloading
     */
    class JsonHelpers
    {
    public:
        // Parse JSON array to vector - function template
        template <typename T>
        static std::vector<T> parseArray(const json &j, const std::string &key)
        {
            std::vector<T> result;
            if (j.contains(key) && j[key].is_array())
            {
                for (const auto &item : j[key])
                {
                    result.push_back(item.get<T>());
                }
            }
            return result;
        }

        // Overloaded getString - demonstrates function overloading
        static std::string getString(const json &j, const std::string &key)
        {
            return j.contains(key) && j[key].is_string() ? j[key].get<std::string>() : "";
        }

        static std::string getString(const json &j, const std::string &key, const std::string &defaultVal)
        {
            return j.contains(key) && j[key].is_string() ? j[key].get<std::string>() : defaultVal;
        }

        // Overloaded getInt
        static int getInt(const json &j, const std::string &key)
        {
            return j.contains(key) && j[key].is_number() ? j[key].get<int>() : 0;
        }

        static int getInt(const json &j, const std::string &key, int defaultVal)
        {
            return j.contains(key) && j[key].is_number() ? j[key].get<int>() : defaultVal;
        }

        // Overloaded getDouble
        static double getDouble(const json &j, const std::string &key)
        {
            return j.contains(key) && j[key].is_number() ? j[key].get<double>() : 0.0;
        }

        static double getDouble(const json &j, const std::string &key, double defaultVal)
        {
            return j.contains(key) && j[key].is_number() ? j[key].get<double>() : defaultVal;
        }

        // Parse comma-separated tags to JSON array
        static json tagsToJson(const std::string &tagsStr)
        {
            json arr = json::array();
            if (tagsStr.empty())
                return arr;

            std::stringstream ss(tagsStr);
            std::string tag;
            while (std::getline(ss, tag, ','))
            {
                // Trim whitespace
                size_t start = tag.find_first_not_of(" \t");
                size_t end = tag.find_last_not_of(" \t");
                if (start != std::string::npos)
                {
                    arr.push_back(tag.substr(start, end - start + 1));
                }
            }
            return arr;
        }

        // Convert JSON array to comma-separated string
        static std::string jsonToTags(const json &arr)
        {
            if (!arr.is_array() || arr.empty())
                return "";

            std::string result;
            for (size_t i = 0; i < arr.size(); ++i)
            {
                if (i > 0)
                    result += ",";
                result += arr[i].get<std::string>();
            }
            return result;
        }
    };

} // namespace utils
