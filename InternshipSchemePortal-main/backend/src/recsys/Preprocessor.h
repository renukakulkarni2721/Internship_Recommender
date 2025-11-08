#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <unordered_set>

namespace recsys
{

    /**
     * Text preprocessing utilities
     * Demonstrates: Function overloading, template usage
     */
    class Preprocessor
    {
    public:
        // Common English stopwords
        static const std::unordered_set<std::string> &getStopwords()
        {
            static std::unordered_set<std::string> stopwords = {
                "a", "an", "and", "are", "as", "at", "be", "by", "for", "from",
                "has", "he", "in", "is", "it", "its", "of", "on", "that", "the",
                "to", "was", "will", "with", "this", "your", "you", "we", "can"};
            return stopwords;
        }

        // Convert to lowercase and remove non-alphanumeric (simple ASCII fold)
        static std::string normalize(const std::string &text)
        {
            std::string result;
            result.reserve(text.size());

            for (char c : text)
            {
                if (std::isalnum(static_cast<unsigned char>(c)))
                {
                    result += std::tolower(static_cast<unsigned char>(c));
                }
                else if (std::isspace(static_cast<unsigned char>(c)))
                {
                    result += ' ';
                }
            }

            return result;
        }

        // Tokenize string into words
        static std::vector<std::string> tokenize(const std::string &text)
        {
            std::vector<std::string> tokens;
            std::istringstream iss(text);
            std::string word;

            while (iss >> word)
            {
                tokens.push_back(word);
            }

            return tokens;
        }

        // Remove stopwords from token list
        static std::vector<std::string> removeStopwords(const std::vector<std::string> &tokens)
        {
            std::vector<std::string> filtered;
            const auto &stopwords = getStopwords();

            for (const auto &token : tokens)
            {
                if (stopwords.find(token) == stopwords.end() && token.length() > 2)
                {
                    filtered.push_back(token);
                }
            }

            return filtered;
        }

        // Simple suffix-stripping stemmer (Porter-like, very simplified)
        static std::string stem(const std::string &word)
        {
            std::string w = word;

            // Remove common suffixes
            if (w.length() > 4)
            {
                if (w.ends_with("ing"))
                    w = w.substr(0, w.length() - 3);
                else if (w.ends_with("ed"))
                    w = w.substr(0, w.length() - 2);
                else if (w.ends_with("ly"))
                    w = w.substr(0, w.length() - 2);
                else if (w.ends_with("er"))
                    w = w.substr(0, w.length() - 2);
                else if (w.ends_with("est"))
                    w = w.substr(0, w.length() - 3);
                else if (w.ends_with("ion"))
                    w = w.substr(0, w.length() - 3);
                else if (w.ends_with("ment"))
                    w = w.substr(0, w.length() - 4);
            }

            return w;
        }

        // Process single string - function overloading example
        static std::vector<std::string> process(const std::string &text)
        {
            std::string normalized = normalize(text);
            std::vector<std::string> tokens = tokenize(normalized);
            std::vector<std::string> filtered = removeStopwords(tokens);

            // Stem each token
            for (auto &token : filtered)
            {
                token = stem(token);
            }

            return filtered;
        }

        // Process vector of strings - function overloading example
        static std::vector<std::string> process(const std::vector<std::string> &texts)
        {
            std::vector<std::string> allTokens;

            for (const auto &text : texts)
            {
                auto tokens = process(text);
                allTokens.insert(allTokens.end(), tokens.begin(), tokens.end());
            }

            return allTokens;
        }
    };

} // namespace recsys
