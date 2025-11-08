cmake_minimum_required(VERSION 3.15)
project(InternshipRecommender VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find SQLite3
# find_package(SQLite3 REQUIRED)
find_package(Threads REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/app/AppServer.cpp
    src/db/Database.cpp
    src/third_party/sqlite3.c
)

# Header files
set(HEADERS
    src/app/AppServer.h
    src/db/Database.h
    src/models/Student.h
    src/models/Internship.h
    src/repos/BaseRepository.h
    src/repos/StudentRepo.h
    src/repos/InternshipRepo.h
    src/recsys/IRecommender.h
    src/recsys/TfIdfRecommender.h
    src/recsys/Preprocessor.h
    src/recsys/TfIdfVectorizer.h
    src/recsys/Similarity.h
    src/recsys/Scorer.h
    src/utils/Logger.h
    src/utils/Timer.h
    src/utils/JsonHelpers.h
)

# Create executable
add_executable(internship_server ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(internship_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/third_party
)

# Link libraries
target_link_libraries(internship_server PRIVATE
    Threads::Threads
)

# Platform-specific settings
if(WIN32)
    target_link_libraries(internship_server PRIVATE ws2_32 wsock32)
endif()

# Install target
install(TARGETS internship_server DESTINATION bin)

# Copy migrations
install(DIRECTORY src/db/migrations DESTINATION share/internship_server)

message(STATUS "CMake configuration complete")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
