#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>
#include <algorithm>

namespace recsys
{

   
    template <typename TokenT = std::string>
    class TfIdfVectorizer
    {
    public:
        TfIdfVectorizer() = default;

        void fit(const std::vector<std::vector<TokenT>> &corpus)
        {
            vocabulary_.clear();
            idf_.clear();
            docCount_ = corpus.size();

            std::unordered_map<TokenT, int> docFreq;

            for (const auto &doc : corpus)
            {
                std::unordered_set<TokenT> uniqueTokens(doc.begin(), doc.end());

                for (const auto &token : uniqueTokens)
                {
                    docFreq[token]++;
                }
            }

            int idx = 0;
            for (const auto &[token, df] : docFreq)
            {
                vocabulary_[token] = idx++;
                // IDF = log(N / df)
                idf_[token] = std::log(static_cast<double>(docCount_) / df);
            }
        }

        std::unordered_map<int, double> transform(const std::vector<TokenT> &doc) const
        {
            std::unordered_map<int, double> vector;

            // Compute term frequency
            std::unordered_map<TokenT, int> tf;
            for (const auto &token : doc)
            {
                tf[token]++;
            }

            // Compute TF-IDF
            for (const auto &[token, freq] : tf)
            {
                auto vocabIt = vocabulary_.find(token);
                if (vocabIt != vocabulary_.end())
                {
                    int idx = vocabIt->second;
                    double tfidf = freq * getIdf(token);
                    vector[idx] = tfidf;
                }
            }

            // Normalize (L2 norm)
            double norm = 0.0;
            for (const auto &[idx, val] : vector)
            {
                norm += val * val;
            }
            norm = std::sqrt(norm);

            if (norm > 0)
            {
                for (auto &[idx, val] : vector)
                {
                    val /= norm;
                }
            }

            return vector;
        }

        // Fit and transform
        std::vector<std::unordered_map<int, double>> fitTransform(
            const std::vector<std::vector<TokenT>> &corpus)
        {
            fit(corpus);

            std::vector<std::unordered_map<int, double>> vectors;
            vectors.reserve(corpus.size());

            for (const auto &doc : corpus)
            {
                vectors.push_back(transform(doc));
            }

            return vectors;
        }

        int vocabularySize() const { return vocabulary_.size(); }

        double getIdf(const TokenT &token) const
        {
            auto it = idf_.find(token);
            return it != idf_.end() ? it->second : 0.0;
        }

        const std::unordered_map<TokenT, int> &vocabulary() const { return vocabulary_; }

    private:
        std::unordered_map<TokenT, int> vocabulary_;
        std::unordered_map<TokenT, double> idf_;
        int docCount_ = 0;
    };

} // namespace recsys
