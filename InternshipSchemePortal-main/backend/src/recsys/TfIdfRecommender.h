#pragma once

#include "IRecommender.h"
#include "Preprocessor.h"
#include "TfIdfVectorizer.h"
#include "Similarity.h"
#include "Scorer.h"
#include "../repos/InternshipRepo.h"
#include <memory>
#include <mutex>
#include <algorithm>

namespace recsys
{

    class TfIdfRecommender : public IRecommender
    {
    public:
        explicit TfIdfRecommender(std::shared_ptr<repos::InternshipRepository> internshipRepo)
            : internshipRepo_(internshipRepo),
              wText_(0.4), wLoc_(0.2), wStip_(0.15), wRec_(0.15), wRat_(0.1)
        {
            reindex();
        }

        void setWeights(double text, double loc, double stip, double rec, double rat)
        {
            std::lock_guard<std::mutex> lock(mutex_);
            wText_ = text;
            wLoc_ = loc;
            wStip_ = stip;
            wRec_ = rec;
            wRat_ = rat;
        }

        void reindex() override
        {
            std::lock_guard<std::mutex> lock(mutex_);

            internships_ = internshipRepo_->findAll();

            if (internships_.empty())
            {
                return;
            }

            std::vector<std::vector<std::string>> corpus;
            corpus.reserve(internships_.size());

            for (const auto &internship : internships_)
            {
                std::string doc = internship.buildDocument();
                auto tokens = Preprocessor::process(doc);
                corpus.push_back(tokens);
            }

            vectors_ = vectorizer_.fitTransform(corpus);
        }

        std::vector<Recommendation> recommend(
            const models::Student &student,
            size_t topN = 10) override
        {
            std::lock_guard<std::mutex> lock(mutex_);

            if (internships_.empty() || vectors_.empty())
            {
                return {};
            }

            // Build student query document
            std::string studentDoc = student.buildDocument();
            auto studentTokens = Preprocessor::process(studentDoc);
            auto studentVector = vectorizer_.transform(studentTokens);

            // Score all internships
            std::vector<Recommendation> recommendations;
            recommendations.reserve(internships_.size());

            for (size_t i = 0; i < internships_.size(); ++i)
            {
                const auto &internship = internships_[i];
                const auto &internVector = vectors_[i];

                // Compute text similarity
                double textSim = Similarity::cosine(studentVector, internVector);

                // Compute other signals
                double locScore = Scorer::locationScore(student.location(), internship.location());
                double stipScore = Scorer::stipendScore(internship.stipendMax());
                double recScore = Scorer::recencyScore(internship.postedAt());
                double ratScore = Scorer::ratingScore(internship.rating());

                // Combined score
                double finalScore = Scorer::combinedScore(
                    textSim, locScore, stipScore, recScore, ratScore,
                    wText_, wLoc_, wStip_, wRec_, wRat_);

                Recommendation rec;
                rec.internshipId = internship.id();
                rec.internship = internship;
                rec.score = finalScore;
                rec.textSimilarity = textSim;
                rec.locationScore = locScore;
                rec.stipendScore = stipScore;
                rec.recencyScore = recScore;
                rec.ratingScore = ratScore;

                recommendations.push_back(rec);
            }

            // Sort by score descending
            std::sort(recommendations.begin(), recommendations.end(),
                      [](const Recommendation &a, const Recommendation &b)
                      {
                          return a.score > b.score;
                      });

            // Return top N
            if (recommendations.size() > topN)
            {
                recommendations.resize(topN);
            }

            return recommendations;
        }

    private:
        std::shared_ptr<repos::InternshipRepository> internshipRepo_;
        TfIdfVectorizer<std::string> vectorizer_;
        std::vector<models::Internship> internships_;
        std::vector<std::unordered_map<int, double>> vectors_;
        std::mutex mutex_;

        // Scoring weights
        double wText_, wLoc_, wStip_, wRec_, wRat_;
    };

} // namespace recsys
