#include "AppServer.h"
#include "../utils/Timer.h"
#include <fstream>
#include <sstream>
#include <filesystem>

namespace app
{

    AppServer::AppServer(const std::string &dbPath, int port)
        : port_(port)
    {

        // Initialize database
        db_ = std::make_shared<db::Database>(dbPath);

        // Run migrations
        utils::Logger::getInstance().info("Running database migrations...");
        std::ifstream migrationFile("src/db/migrations/001_init.sql");
        if (migrationFile.is_open())
        {
            std::stringstream buffer;
            buffer << migrationFile.rdbuf();
            db_->execute(buffer.str());
            migrationFile.close();
        }

        // Initialize repositories
        studentRepo_ = std::make_shared<repos::StudentRepository>(db_);
        internshipRepo_ = std::make_shared<repos::InternshipRepository>(db_);

        // Initialize recommender
        recommender_ = std::make_shared<recsys::TfIdfRecommender>(internshipRepo_);

        // Setup routes
        setupRoutes();

        utils::Logger::getInstance().info("AppServer initialized on port " + std::to_string(port_));
    }

    void AppServer::setupRoutes()
    {
        // Enable CORS
        server_.set_default_headers({{"Access-Control-Allow-Origin", "*"},
                                     {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"},
                                     {"Access-Control-Allow-Headers", "Content-Type"}});

        // Health check
        server_.Get("/api/v1/health", [this](const httplib::Request &req, httplib::Response &res)
                    { handleHealth(req, res); });

        // Internships
        server_.Get("/api/v1/internships", [this](const httplib::Request &req, httplib::Response &res)
                    { handleGetInternships(req, res); });

        server_.Get(R"(/api/v1/internships/(\d+))", [this](const httplib::Request &req, httplib::Response &res)
                    { handleGetInternshipById(req, res); });

        server_.Post("/api/v1/internships/import", [this](const httplib::Request &req, httplib::Response &res)
                     { handleImportInternships(req, res); });

        // Recommendations
        server_.Get("/api/v1/recommendations", [this](const httplib::Request &req, httplib::Response &res)
                    { handleGetRecommendations(req, res); });

        // Students
        server_.Post("/api/v1/students", [this](const httplib::Request &req, httplib::Response &res)
                     { handleCreateStudent(req, res); });

        server_.Get(R"(/api/v1/students/(\d+))", [this](const httplib::Request &req, httplib::Response &res)
                    { handleGetStudent(req, res); });

        // Interactions
        server_.Post("/api/v1/interactions", [this](const httplib::Request &req, httplib::Response &res)
                     { handleSaveInteraction(req, res); });

        server_.Get("/api/v1/shortlist", [this](const httplib::Request &req, httplib::Response &res)
                    { handleGetShortlist(req, res); });

        // Serve static files if directory is set
        if (!staticDir_.empty() && std::filesystem::exists(staticDir_))
        {
            server_.set_mount_point("/", staticDir_);
            utils::Logger::getInstance().info("Serving static files from: " + staticDir_);
        }
    }

    void AppServer::start()
    {
        utils::Logger::getInstance().info("Starting server on http://localhost:" + std::to_string(port_));
        server_.listen("0.0.0.0", port_);
    }

    void AppServer::stop()
    {
        server_.stop();
        utils::Logger::getInstance().info("Server stopped");
    }

    void AppServer::handleHealth(const httplib::Request &req, httplib::Response &res)
    {
        json response = {
            {"status", "ok"},
            {"internships_count", internshipRepo_->count()},
            {"students_count", studentRepo_->count()}};
        sendJson(res, response);
    }

    void AppServer::handleGetInternships(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            std::string query = req.has_param("query") ? req.get_param_value("query") : "";
            std::string location = req.has_param("location") ? req.get_param_value("location") : "";
            std::string mode = req.has_param("mode") ? req.get_param_value("mode") : "";
            int stipendMin = req.has_param("stipend_min") ? std::stoi(req.get_param_value("stipend_min")) : 0;
            int limit = req.has_param("limit") ? std::stoi(req.get_param_value("limit")) : 100;

            auto internships = internshipRepo_->search(query, location, mode, stipendMin, limit);

            json response = json::array();
            for (const auto &internship : internships)
            {
                response.push_back(internship.toJson());
            }

            sendJson(res, response);
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::handleGetInternshipById(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            int id = std::stoi(req.matches[1]);
            auto internship = internshipRepo_->findById(id);

            if (internship)
            {
                sendJson(res, internship->toJson());
            }
            else
            {
                sendError(res, "Internship not found", 404);
            }
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::handleImportInternships(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            // Expect CSV in request body
            if (req.body.empty())
            {
                sendError(res, "Empty request body", 400);
                return;
            }

            importFromCSV(req.body);

            // Reindex recommender
            recommender_->reindex();

            json response = {
                {"status", "success"},
                {"message", "Internships imported successfully"},
                {"total_count", internshipRepo_->count()}};

            sendJson(res, response);
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::handleGetRecommendations(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            if (!req.has_param("student_id"))
            {
                sendError(res, "Missing student_id parameter", 400);
                return;
            }

            int studentId = std::stoi(req.get_param_value("student_id"));
            int topN = req.has_param("top_n") ? std::stoi(req.get_param_value("top_n")) : 10;

            auto student = studentRepo_->findById(studentId);
            if (!student)
            {
                sendError(res, "Student not found", 404);
                return;
            }

            utils::Timer timer("Recommendation");
            auto recommendations = recommender_->recommend(*student, topN);

            json response = json::array();
            for (const auto &rec : recommendations)
            {
                response.push_back(rec.toJson());
            }

            sendJson(res, response);
            utils::Logger::getInstance().info("Generated " + std::to_string(recommendations.size()) +
                                              " recommendations in " + std::to_string(timer.elapsed()) + "ms");
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::handleCreateStudent(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            json body = json::parse(req.body);
            auto student = models::Student::fromJson(body);

            int id = studentRepo_->create(student);
            student.setId(id);

            json response = student.toJson();
            sendJson(res, response, 201);
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::handleGetStudent(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            int id = std::stoi(req.matches[1]);
            auto student = studentRepo_->findById(id);

            if (student)
            {
                sendJson(res, student->toJson());
            }
            else
            {
                sendError(res, "Student not found", 404);
            }
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::handleSaveInteraction(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            json body = json::parse(req.body);

            int studentId = body["student_id"];
            int internshipId = body["internship_id"];
            int saved = body.value("saved", 0);
            int applied = body.value("applied", 0);
            int liked = body.value("liked", 0);
            std::string note = body.value("note", "");

            auto stmt = db_->prepare(
                "INSERT OR REPLACE INTO interactions "
                "(student_id, internship_id, saved, applied, liked, note, updated_at) "
                "VALUES (?, ?, ?, ?, ?, ?, datetime('now'))");

            stmt->bind(1, studentId);
            stmt->bind(2, internshipId);
            stmt->bind(3, saved);
            stmt->bind(4, applied);
            stmt->bind(5, liked);
            stmt->bind(6, note);
            stmt->step();

            json response = {{"status", "success"}};
            sendJson(res, response);
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::handleGetShortlist(const httplib::Request &req, httplib::Response &res)
    {
        try
        {
            if (!req.has_param("student_id"))
            {
                sendError(res, "Missing student_id parameter", 400);
                return;
            }

            int studentId = std::stoi(req.get_param_value("student_id"));

            auto stmt = db_->prepare(
                "SELECT i.* FROM internships i "
                "JOIN interactions int ON i.id = int.internship_id "
                "WHERE int.student_id = ? AND (int.saved = 1 OR int.applied = 1)");
            stmt->bind(1, studentId);

            json response = json::array();
            while (stmt->step())
            {
                models::Internship internship;
                // Parse internship from stmt (simplified)
                response.push_back(internship.toJson());
            }

            sendJson(res, response);
        }
        catch (const std::exception &e)
        {
            sendError(res, e.what(), 500);
        }
    }

    void AppServer::sendJson(httplib::Response &res, const json &data, int status)
    {
        res.status = status;
        res.set_content(data.dump(), "application/json");
    }

    void AppServer::sendError(httplib::Response &res, const std::string &message, int status)
    {
        json error = {
            {"error", message},
            {"status", status}};
        sendJson(res, error, status);
    }

    void AppServer::importFromCSV(const std::string &csvContent)
    {
        std::istringstream stream(csvContent);
        std::string line;

        // Skip header
        std::getline(stream, line);

        int count = 0;
        db_->beginTransaction();

        try
        {
            while (std::getline(stream, line))
            {
                if (line.empty())
                    continue;

                std::vector<std::string> fields;
                std::stringstream ss(line);
                std::string field;

                while (std::getline(ss, field, ','))
                {
                    fields.push_back(field);
                }

                if (fields.size() < 10)
                    continue;

                models::Internship internship;
                internship.setTitle(fields[0]);
                internship.setCompany(fields[1]);
                internship.setLocation(fields[2]);
                internship.setMode(fields[3]);
                internship.setStipendMin(std::stoi(fields[4]));
                internship.setStipendMax(std::stoi(fields[5]));
                internship.setDurationWeeks(std::stoi(fields[6]));
                internship.setPostedAt(fields[7]);
                internship.setDescription(fields[8]);

                // Parse tags
                std::vector<std::string> tags;
                std::stringstream tagStream(fields[9]);
                std::string tag;
                while (std::getline(tagStream, tag, ';'))
                {
                    tags.push_back(tag);
                }
                internship.setTags(tags);

                if (fields.size() > 10)
                {
                    internship.setRating(std::stod(fields[10]));
                }
                if (fields.size() > 11)
                {
                    internship.setSourceUrl(fields[11]);
                }

                internshipRepo_->create(internship);
                count++;
            }

            db_->commit();
            utils::Logger::getInstance().info("Imported " + std::to_string(count) + " internships");
        }
        catch (...)
        {
            db_->rollback();
            throw;
        }
    }

} // namespace app
