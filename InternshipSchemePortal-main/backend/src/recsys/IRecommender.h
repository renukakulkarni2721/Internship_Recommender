#pragma once

#include "../models/Student.h"
#include "../models/Internship.h"
#include "../third_party/json.hpp"
#include <vector>
#include <string>

namespace recsys
{

    using json = nlohmann::json;

    struct Recommendation
    {
        int internshipId;
        models::Internship internship;
        double score;
        double textSimilarity;
        double locationScore;
        double stipendScore;
        double recencyScore;
        double ratingScore;

        json toJson() const
        {
            json j = internship.toJson();
            j["recommendation_score"] = score;
            j["score_breakdown"] = {
                {"text_similarity", textSimilarity},
                {"location", locationScore},
                {"stipend", stipendScore},
                {"recency", recencyScore},
                {"rating", ratingScore}};
            return j;
        }
    };

    class IRecommender
    {
    public:
        virtual ~IRecommender() = default;

        virtual std::vector<Recommendation> recommend(
            const models::Student &student,
            size_t topN = 10) = 0;

        virtual void reindex()
        {
        }
    };

} // namespace recsys
