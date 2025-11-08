# Internship Recommender - Backend

A high-performance C++20 backend for internship recommendation system with TF-IDF based content filtering.

## Features

- **REST API** for internship search and recommendations
- **TF-IDF based recommendation engine** with multi-signal scoring
- **SQLite database** with RAII wrapper
- **Header-only dependencies** for minimal setup
- **Thread-safe** operations with mutex protection
- **OOP design patterns**: inheritance, polymorphism, templates, operator overloading

## Prerequisites

### Linux/macOS:

```bash
# Install build tools
sudo apt-get install build-essential cmake   # Ubuntu/Debian
brew install cmake                             # macOS

# Install SQLite3
sudo apt-get install libsqlite3-dev           # Ubuntu/Debian
brew install sqlite3                           # macOS
```

### Windows:

- Install [MinGW-w64](https://www.mingw-w64.org/) or MSVC
- Install [SQLite3](https://www.sqlite.org/download.html)
- Add to PATH

## Download Third-Party Headers

Before building, download the required header-only libraries:

```bash
cd src/third_party

# Download nlohmann/json
curl -L -o json.hpp https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp

# Download cpp-httplib
curl -L -o httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h
```

See `src/third_party/DOWNLOAD_INSTRUCTIONS.txt` for PowerShell commands on Windows.

## Build

### Option 1: Simple Build Script (Recommended)

**Linux/macOS:**

```bash
chmod +x build.sh
./build.sh
```

**Windows:**

```cmd
build.bat
```

### Option 2: CMake

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

## Run

### Start the server:

```bash
cd build
./internship_server                    # Linux/macOS
internship_server.exe                   # Windows
```

### Command-line options:

```bash
./internship_server --port 8080 --db internships.db --static ../web/dist
```

### API Endpoints:

- `GET /api/v1/health` - Health check
- `GET /api/v1/internships` - List/search internships
- `GET /api/v1/internships/{id}` - Get internship by ID
- `POST /api/v1/internships/import` - Import CSV data
- `GET /api/v1/recommendations?student_id=X` - Get recommendations
- `POST /api/v1/students` - Create student profile
- `GET /api/v1/students/{id}` - Get student profile
- `POST /api/v1/interactions` - Save/like/apply
- `GET /api/v1/shortlist?student_id=X` - Get saved/applied list

## Import Sample Data

```bash
curl -X POST http://localhost:8080/api/v1/internships/import \
  -H "Content-Type: text/csv" \
  --data-binary @../sample_data/sample_internships.csv
```

## Project Structure

```
backend/
├── src/
│   ├── main.cpp              # Entry point
│   ├── app/
│   │   ├── AppServer.h       # REST API server
│   │   └── AppServer.cpp
│   ├── db/
│   │   ├── Database.h        # SQLite wrapper
│   │   ├── Database.cpp
│   │   └── migrations/       # SQL schemas
│   ├── models/
│   │   ├── Student.h         # Student model
│   │   └── Internship.h      # Internship model
│   ├── repos/
│   │   ├── BaseRepository.h  # Abstract repository
│   │   ├── StudentRepo.h     # Student repository
│   │   └── InternshipRepo.h  # Internship repository
│   ├── recsys/
│   │   ├── IRecommender.h    # Recommender interface
│   │   ├── TfIdfRecommender.h # TF-IDF implementation
│   │   ├── Preprocessor.h     # Text preprocessing
│   │   ├── TfIdfVectorizer.h  # TF-IDF vectorization
│   │   ├── Similarity.h       # Similarity metrics
│   │   └── Scorer.h           # Multi-signal scoring
│   ├── utils/
│   │   ├── Logger.h           # Thread-safe logger
│   │   ├── Timer.h            # RAII timer
│   │   └── JsonHelpers.h      # JSON utilities
│   └── third_party/
│       ├── httplib.h          # cpp-httplib
│       ├── json.hpp           # nlohmann/json
│       └── eigen/             # Eigen (optional)
├── tests/                     # Unit tests
├── build.sh                   # Build script
├── run.sh                     # Run script
├── CMakeLists.txt             # CMake config
└── README.md                  # This file
```

## Architecture Highlights

### OOP Concepts Demonstrated:

1. **Inheritance & Polymorphism**: `IRepository<T>` → `StudentRepository`, `IRecommender` → `TfIdfRecommender`
2. **Virtual Functions**: Pure virtual methods in interfaces, overridden in concrete classes
3. **Class Templates**: `IRepository<T>`, `TfIdfVectorizer<TokenT>`
4. **Function Templates**: `clamp<T>()`, `parseArray<T>()`
5. **Function Overloading**: `process(string)` vs `process(vector<string>)`
6. **Operator Overloading**: `operator<<` for Student and Internship
7. **RAII**: Database connection, Timer, file handles
8. **Composition**: AppServer contains repositories and recommender

## Performance

- **Recommendation latency**: <300ms for 500 internships (typical laptop)
- **Thread-safe**: Mutex-protected caches and indexes
- **Incremental updates**: Add new internships without full reindex

## Testing

```bash
cd tests
./run_tests.sh
```

## Troubleshooting

### SQLite not found:

```bash
# Ubuntu/Debian
sudo apt-get install libsqlite3-dev

# macOS
brew install sqlite3

# Windows: Download from https://www.sqlite.org/download.html
```

### httplib.h or json.hpp missing:

```bash
cd src/third_party
# Follow instructions in DOWNLOAD_INSTRUCTIONS.txt
```

## License

MIT License - See LICENSE file for details
