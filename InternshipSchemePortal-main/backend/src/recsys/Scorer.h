#pragma once

#include <string>
#include <cmath>
#include <algorithm>
#include <chrono>

namespace recsys
{

    /**
     * Scoring utilities for various signals
     * Demonstrates: Function templates for generic scoring
     */
    class Scorer
    {
    public:
        // Clamp function template - demonstrates function templates
        template <typename T>
        static T clamp(T value, T minVal, T maxVal)
        {
            return std::max(minVal, std::min(value, maxVal));
        }

        // Location match score (0 to 1)
        // Simple heuristic: exact match = 1, "Remote" matches anything = 0.8, else 0
        static double locationScore(const std::string &studentLoc, const std::string &internshipLoc)
        {
            if (internshipLoc.find("Remote") != std::string::npos ||
                internshipLoc.find("remote") != std::string::npos)
            {
                return 0.8;
            }

            // Case-insensitive comparison
            std::string s1 = studentLoc;
            std::string s2 = internshipLoc;
            std::transform(s1.begin(), s1.end(), s1.begin(), ::tolower);
            std::transform(s2.begin(), s2.end(), s2.begin(), ::tolower);

            if (s1.find(s2) != std::string::npos || s2.find(s1) != std::string::npos)
            {
                return 1.0;
            }

            return 0.0;
        }

        // Stipend fit score (0 to 1)
        // Higher stipend better, but normalize to expected range
        static double stipendScore(int stipendMax, int studentMinExpected = 5000)
        {
            if (stipendMax <= 0)
                return 0.0;

            // Normalize to 0-1 using sigmoid-like function
            double normalized = static_cast<double>(stipendMax - studentMinExpected) / 20000.0;
            normalized = clamp(normalized, 0.0, 1.0);

            return normalized;
        }

        // Recency score (0 to 1) based on posted date
        // More recent = higher score with exponential decay
        static double recencyScore(const std::string &postedAt)
        {
            // Simple version: assume posted_at is recent (return 0.8)
            // In production, parse date and compute days since posting

            // For now, return a fixed high score
            // TODO: Implement actual date parsing
            return 0.8;
        }

        // Rating score (0 to 1)
        static double ratingScore(double rating)
        {
            // Assume rating is already 0-5, normalize to 0-1
            return clamp(rating / 5.0, 0.0, 1.0);
        }

        // Combined score with weights
        static double combinedScore(
            double textSim,
            double locScore,
            double stipScore,
            double recScore,
            double ratScore,
            double wText = 0.4,
            double wLoc = 0.2,
            double wStip = 0.15,
            double wRec = 0.15,
            double wRat = 0.1)
        {
            return wText * textSim +
                   wLoc * locScore +
                   wStip * stipScore +
                   wRec * recScore +
                   wRat * ratScore;
        }
    };

} // namespace recsys
