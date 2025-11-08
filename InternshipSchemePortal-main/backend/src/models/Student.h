#pragma once

#include <string>
#include <vector>
#include <ostream>
#include "../third_party/json.hpp"

namespace models
{

    using json = nlohmann::json;

    /**
     * Student data model
     * Demonstrates: Encapsulation, operator overloading (<<), JSON serialization
     */
    class Student
    {
    public:
        Student() : id_(0) {}

        // Getters
        int id() const { return id_; }
        const std::string &name() const { return name_; }
        const std::string &eduLevel() const { return eduLevel_; }
        const std::string &location() const { return location_; }
        const std::vector<std::string> &skills() const { return skills_; }
        const json &preferences() const { return preferences_; }
        const std::string &createdAt() const { return createdAt_; }

        // Setters
        void setId(int id) { id_ = id; }
        void setName(const std::string &name) { name_ = name; }
        void setEduLevel(const std::string &level) { eduLevel_ = level; }
        void setLocation(const std::string &loc) { location_ = loc; }
        void setSkills(const std::vector<std::string> &skills) { skills_ = skills; }
        void setPreferences(const json &prefs) { preferences_ = prefs; }
        void setCreatedAt(const std::string &time) { createdAt_ = time; }

        // Convert to JSON
        json toJson() const
        {
            json j;
            j["id"] = id_;
            j["name"] = name_;
            j["edu_level"] = eduLevel_;
            j["location"] = location_;
            j["skills"] = skills_;
            j["preferences"] = preferences_;
            j["created_at"] = createdAt_;
            return j;
        }

        // Create from JSON
        static Student fromJson(const json &j)
        {
            Student s;
            if (j.contains("id"))
                s.id_ = j["id"];
            if (j.contains("name"))
                s.name_ = j["name"];
            if (j.contains("edu_level"))
                s.eduLevel_ = j["edu_level"];
            if (j.contains("location"))
                s.location_ = j["location"];

            if (j.contains("skills") && j["skills"].is_array())
            {
                for (const auto &skill : j["skills"])
                {
                    s.skills_.push_back(skill.get<std::string>());
                }
            }

            if (j.contains("preferences"))
            {
                s.preferences_ = j["preferences"];
            }

            if (j.contains("created_at"))
                s.createdAt_ = j["created_at"];

            return s;
        }

        // Build pseudo-document for recommendation (skills + edu + prefs)
        std::string buildDocument() const
        {
            std::string doc = name_ + " " + eduLevel_ + " " + location_;
            for (const auto &skill : skills_)
            {
                doc += " " + skill;
            }
            // Add preference keywords if available
            if (preferences_.contains("interests") && preferences_["interests"].is_array())
            {
                for (const auto &interest : preferences_["interests"])
                {
                    doc += " " + interest.get<std::string>();
                }
            }
            return doc;
        }

        // Operator overloading for easy logging
        friend std::ostream &operator<<(std::ostream &os, const Student &s)
        {
            os << "Student{id=" << s.id_ << ", name=" << s.name_
               << ", edu=" << s.eduLevel_ << ", loc=" << s.location_ << "}";
            return os;
        }

    private:
        int id_;
        std::string name_;
        std::string eduLevel_;
        std::string location_;
        std::vector<std::string> skills_;
        json preferences_;
        std::string createdAt_;
    };

} // namespace models
