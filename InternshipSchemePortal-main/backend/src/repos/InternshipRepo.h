#pragma once

#include "BaseRepository.h"
#include "../models/Internship.h"
#include "../db/Database.h"
#include <memory>
#include <sstream>

namespace repos
{

    /**
     * Internship repository - demonstrates inheritance
     */
    class InternshipRepository : public IRepository<models::Internship>
    {
    public:
        explicit InternshipRepository(std::shared_ptr<db::Database> db) : db_(db) {}

        std::optional<models::Internship> findById(int id) override
        {
            auto stmt = db_->prepare("SELECT * FROM internships WHERE id = ?");
            stmt->bind(1, id);

            if (stmt->step())
            {
                return parseInternship(*stmt);
            }
            return std::nullopt;
        }

        std::vector<models::Internship> findAll() override
        {
            auto stmt = db_->prepare("SELECT * FROM internships ORDER BY posted_at DESC");
            std::vector<models::Internship> internships;

            while (stmt->step())
            {
                internships.push_back(parseInternship(*stmt));
            }

            return internships;
        }

        // Advanced search with filters
        std::vector<models::Internship> search(
            const std::string &query,
            const std::string &location,
            const std::string &mode,
            int stipendMin,
            int limit = 100)
        {
            std::string sql = "SELECT * FROM internships WHERE 1=1";
            std::vector<std::string> params;

            if (!query.empty())
            {
                sql += " AND (title LIKE ? OR description LIKE ? OR company LIKE ?)";
            }
            if (!location.empty())
            {
                sql += " AND location LIKE ?";
            }
            if (!mode.empty())
            {
                sql += " AND mode = ?";
            }
            if (stipendMin > 0)
            {
                sql += " AND stipend_max >= ?";
            }

            sql += " ORDER BY posted_at DESC LIMIT ?";

            auto stmt = db_->prepare(sql);
            int paramIdx = 1;

            if (!query.empty())
            {
                std::string pattern = "%" + query + "%";
                stmt->bind(paramIdx++, pattern);
                stmt->bind(paramIdx++, pattern);
                stmt->bind(paramIdx++, pattern);
            }
            if (!location.empty())
            {
                stmt->bind(paramIdx++, "%" + location + "%");
            }
            if (!mode.empty())
            {
                stmt->bind(paramIdx++, mode);
            }
            if (stipendMin > 0)
            {
                stmt->bind(paramIdx++, stipendMin);
            }
            stmt->bind(paramIdx++, limit);

            std::vector<models::Internship> results;
            while (stmt->step())
            {
                results.push_back(parseInternship(*stmt));
            }

            return results;
        }

        int create(const models::Internship &internship) override
        {
            json tagsJson = json(internship.tags());

            auto stmt = db_->prepare(
                "INSERT INTO internships (title, company, location, mode, stipend_min, stipend_max, "
                "duration_weeks, posted_at, description, tags_json, rating, source_url) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");

            stmt->bind(1, internship.title());
            stmt->bind(2, internship.company());
            stmt->bind(3, internship.location());
            stmt->bind(4, internship.mode());
            stmt->bind(5, internship.stipendMin());
            stmt->bind(6, internship.stipendMax());
            stmt->bind(7, internship.durationWeeks());
            stmt->bind(8, internship.postedAt());
            stmt->bind(9, internship.description());
            stmt->bind(10, tagsJson.dump());
            stmt->bind(11, internship.rating());
            stmt->bind(12, internship.sourceUrl());
            stmt->step();

            return static_cast<int>(db_->lastInsertRowId());
        }

        bool update(const models::Internship &internship) override
        {
            auto stmt = db_->prepare("UPDATE internships SET title = ?, company = ?, location = ?, description = ?, requirements = ?, is_paid = ? WHERE id = ?");
            stmt->bindString(1, internship.getTitle());
            stmt->bindString(2, internship.getCompany());
            stmt->bindString(3, internship.getLocation());
            stmt->bindString(4, internship.getDescription());
            stmt->bindString(5, internship.getRequirements());
            stmt->bindInt(6, internship.isPaid());
            stmt->bindInt(7, internship.getId());
            return stmt->execute();
        }

        void remove(int id) override
        {
            auto stmt = db_->prepare("DELETE FROM internships WHERE id = ?");
            stmt->bind(1, id);
            stmt->step();
        }

        int count() override
        {
            auto stmt = db_->prepare("SELECT COUNT(*) FROM internships");
            stmt->step();
            return stmt->getInt(0);
        }

    private:
        std::shared_ptr<db::Database> db_;

        models::Internship parseInternship(db::Database::Statement &stmt)
        {
            int id = stmt.getInt(0);
            std::string title = stmt.getString(1);
            std::string company = stmt.getString(2);
            std::string location = stmt.getString(3);
            std::string description = stmt.getString(4);
            std::string requirements = stmt.getString(5);
            bool is_paid = stmt.getInt(6);
            return models::Internship(id, title, company, location, description, requirements, is_paid);
        }
    };

} // namespace repos
