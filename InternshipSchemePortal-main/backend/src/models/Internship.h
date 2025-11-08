#pragma once

#include <string>
#include <vector>
#include <ostream>
#include "../third_party/json.hpp"

namespace models
{

    using json = nlohmann::json;

    /**
     * Internship data model
     * Demonstrates: Encapsulation, operator overloading, composition
     */
    class Internship
    {
    public:
        Internship() : id_(0), stipendMin_(0), stipendMax_(0),
                       durationWeeks_(0), rating_(0.0) {}

        // Getters
        int id() const { return id_; }
        const std::string &title() const { return title_; }
        const std::string &company() const { return company_; }
        const std::string &location() const { return location_; }
        const std::string &mode() const { return mode_; }
        int stipendMin() const { return stipendMin_; }
        int stipendMax() const { return stipendMax_; }
        int durationWeeks() const { return durationWeeks_; }
        const std::string &postedAt() const { return postedAt_; }
        const std::string &description() const { return description_; }
        const std::vector<std::string> &tags() const { return tags_; }
        double rating() const { return rating_; }
        const std::string &sourceUrl() const { return sourceUrl_; }

        // Setters
        void setId(int id) { id_ = id; }
        void setTitle(const std::string &title) { title_ = title; }
        void setCompany(const std::string &company) { company_ = company; }
        void setLocation(const std::string &loc) { location_ = loc; }
        void setMode(const std::string &mode) { mode_ = mode; }
        void setStipendMin(int min) { stipendMin_ = min; }
        void setStipendMax(int max) { stipendMax_ = max; }
        void setDurationWeeks(int weeks) { durationWeeks_ = weeks; }
        void setPostedAt(const std::string &time) { postedAt_ = time; }
        void setDescription(const std::string &desc) { description_ = desc; }
        void setTags(const std::vector<std::string> &tags) { tags_ = tags; }
        void setRating(double rating) { rating_ = rating; }
        void setSourceUrl(const std::string &url) { sourceUrl_ = url; }

        // Convert to JSON
        json toJson() const
        {
            json j;
            j["id"] = id_;
            j["title"] = title_;
            j["company"] = company_;
            j["location"] = location_;
            j["mode"] = mode_;
            j["stipend_min"] = stipendMin_;
            j["stipend_max"] = stipendMax_;
            j["duration_weeks"] = durationWeeks_;
            j["posted_at"] = postedAt_;
            j["description"] = description_;
            j["tags"] = tags_;
            j["rating"] = rating_;
            j["source_url"] = sourceUrl_;
            return j;
        }

        // Create from JSON
        static Internship fromJson(const json &j)
        {
            Internship i;
            if (j.contains("id"))
                i.id_ = j["id"];
            if (j.contains("title"))
                i.title_ = j["title"];
            if (j.contains("company"))
                i.company_ = j["company"];
            if (j.contains("location"))
                i.location_ = j["location"];
            if (j.contains("mode"))
                i.mode_ = j["mode"];
            if (j.contains("stipend_min"))
                i.stipendMin_ = j["stipend_min"];
            if (j.contains("stipend_max"))
                i.stipendMax_ = j["stipend_max"];
            if (j.contains("duration_weeks"))
                i.durationWeeks_ = j["duration_weeks"];
            if (j.contains("posted_at"))
                i.postedAt_ = j["posted_at"];
            if (j.contains("description"))
                i.description_ = j["description"];
            if (j.contains("rating"))
                i.rating_ = j["rating"];
            if (j.contains("source_url"))
                i.sourceUrl_ = j["source_url"];

            if (j.contains("tags") && j["tags"].is_array())
            {
                for (const auto &tag : j["tags"])
                {
                    i.tags_.push_back(tag.get<std::string>());
                }
            }

            return i;
        }

        // Build searchable document (title + company + desc + tags)
        std::string buildDocument() const
        {
            std::string doc = title_ + " " + company_ + " " + description_ + " " + location_;
            for (const auto &tag : tags_)
            {
                doc += " " + tag;
            }
            return doc;
        }

        // Operator overloading for easy logging
        friend std::ostream &operator<<(std::ostream &os, const Internship &i)
        {
            os << "Internship{id=" << i.id_ << ", title=" << i.title_
               << ", company=" << i.company_ << ", loc=" << i.location_ << "}";
            return os;
        }

    private:
        int id_;
        std::string title_;
        std::string company_;
        std::string location_;
        std::string mode_;
        int stipendMin_;
        int stipendMax_;
        int durationWeeks_;
        std::string postedAt_;
        std::string description_;
        std::vector<std::string> tags_;
        double rating_;
        std::string sourceUrl_;
    };

} // namespace models
