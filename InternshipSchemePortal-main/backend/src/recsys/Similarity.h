#pragma once

#include <unordered_map>
#include <cmath>
#include <algorithm>

namespace recsys
{

    /**
     * Similarity metrics
     * Demonstrates: Static methods, template functions
     */
    class Similarity
    {
    public:
        // Cosine similarity between two sparse vectors (represented as maps)
        static double cosine(
            const std::unordered_map<int, double> &vec1,
            const std::unordered_map<int, double> &vec2)
        {
            if (vec1.empty() || vec2.empty())
            {
                return 0.0;
            }

            double dotProduct = 0.0;

            // Compute dot product (only non-zero dimensions)
            for (const auto &[idx, val1] : vec1)
            {
                auto it = vec2.find(idx);
                if (it != vec2.end())
                {
                    dotProduct += val1 * it->second;
                }
            }

            // Vectors are already L2-normalized in TfIdfVectorizer
            // So cosine similarity = dot product
            return dotProduct;
        }

        // Generic template version for any vector-like container
        template <typename VecT>
        static double cosineDense(const VecT &vec1, const VecT &vec2)
        {
            if (vec1.size() != vec2.size())
            {
                return 0.0;
            }

            double dotProduct = 0.0;
            double norm1 = 0.0;
            double norm2 = 0.0;

            for (size_t i = 0; i < vec1.size(); ++i)
            {
                dotProduct += vec1[i] * vec2[i];
                norm1 += vec1[i] * vec1[i];
                norm2 += vec2[i] * vec2[i];
            }

            norm1 = std::sqrt(norm1);
            norm2 = std::sqrt(norm2);

            if (norm1 == 0.0 || norm2 == 0.0)
            {
                return 0.0;
            }

            return dotProduct / (norm1 * norm2);
        }

        // Jaccard similarity for sets
        template <typename T>
        static double jaccard(const std::vector<T> &set1, const std::vector<T> &set2)
        {
            std::unordered_set<T> s1(set1.begin(), set1.end());
            std::unordered_set<T> s2(set2.begin(), set2.end());

            std::vector<T> intersection;
            for (const auto &item : s1)
            {
                if (s2.find(item) != s2.end())
                {
                    intersection.push_back(item);
                }
            }

            int unionSize = s1.size() + s2.size() - intersection.size();

            if (unionSize == 0)
                return 0.0;

            return static_cast<double>(intersection.size()) / unionSize;
        }
    };

} // namespace recsys
