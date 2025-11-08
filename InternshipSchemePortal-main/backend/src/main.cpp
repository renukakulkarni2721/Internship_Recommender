#include "app/AppServer.h"
#include "utils/Logger.h"
#include <iostream>
#include <string>

int main(int argc, char *argv[])
{
    // Configure logger
    utils::Logger::getInstance().setLevel(utils::Logger::Level::INFO);
    utils::Logger::getInstance().setLogFile("server.log");

    // Configuration
    std::string dbPath = "internships.db";
    int port = 8080;
    std::string staticDir = "../web/dist";

    // Parse command-line arguments
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--port" && i + 1 < argc)
        {
            port = std::stoi(argv[++i]);
        }
        else if (arg == "--db" && i + 1 < argc)
        {
            dbPath = argv[++i];
        }
        else if (arg == "--static" && i + 1 < argc)
        {
            staticDir = argv[++i];
        }
    }

    try
    {
        // Create and start server
        app::AppServer server(dbPath, port);
        server.setStaticDir(staticDir);

        std::cout << "\n";
        std::cout << "╔═══════════════════════════════════════════════════╗\n";
        std::cout << "║   Internship Recommender Server                  ║\n";
        std::cout << "╠═══════════════════════════════════════════════════╣\n";
        std::cout << "║   API:    http://localhost:" << port << "              ║\n";
        std::cout << "║   Health: http://localhost:" << port << "/api/v1/health ║\n";
        std::cout << "╚═══════════════════════════════════════════════════╝\n";
        std::cout << "\nPress Ctrl+C to stop the server.\n\n";

        server.start();
    }
    catch (const std::exception &e)
    {
        void error(const std::string &msg) { log(Level::LOG_ERROR, msg); }
        return 1;
    }

    return 0;
}
