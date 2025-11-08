#pragma once

#include "../third_party/httplib.h"
#include "../third_party/json.hpp"
#include "../db/Database.h"
#include "../repos/StudentRepo.h"
#include "../repos/InternshipRepo.h"
#include "../recsys/TfIdfRecommender.h"
#include "../utils/Logger.h"
#include <memory>
#include <string>

namespace app
{

    using json = nlohmann::json;

    /**
     * Main application server
     * Demonstrates: Composition, encapsulation, REST API design
     */
    class AppServer
    {
    public:
        AppServer(const std::string &dbPath, int port = 8080);
        ~AppServer() = default;

        void start();
        void stop();

        // Static file serving
        void setStaticDir(const std::string &dir) { staticDir_ = dir; }

    private:
        // Setup routes
        void setupRoutes();

        // Route handlers
        void handleHealth(const httplib::Request &req, httplib::Response &res);
        void handleGetInternships(const httplib::Request &req, httplib::Response &res);
        void handleGetInternshipById(const httplib::Request &req, httplib::Response &res);
        void handleImportInternships(const httplib::Request &req, httplib::Response &res);
        void handleGetRecommendations(const httplib::Request &req, httplib::Response &res);
        void handleCreateStudent(const httplib::Request &req, httplib::Response &res);
        void handleGetStudent(const httplib::Request &req, httplib::Response &res);
        void handleSaveInteraction(const httplib::Request &req, httplib::Response &res);
        void handleGetShortlist(const httplib::Request &req, httplib::Response &res);

        // Helper methods
        void sendJson(httplib::Response &res, const json &data, int status = 200);
        void sendError(httplib::Response &res, const std::string &message, int status = 400);
        void importFromCSV(const std::string &csvContent);

        std::shared_ptr<db::Database> db_;
        std::shared_ptr<repos::StudentRepository> studentRepo_;
        std::shared_ptr<repos::InternshipRepository> internshipRepo_;
        std::shared_ptr<recsys::TfIdfRecommender> recommender_;

        httplib::Server server_;
        int port_;
        std::string staticDir_;
    };

} // namespace app
