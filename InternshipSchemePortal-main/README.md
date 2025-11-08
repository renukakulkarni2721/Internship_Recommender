# Internship Scheme Portal

A full-stack internship recommendation and management system with a C++20 backend featuring TF-IDF based content filtering and a modern React frontend.

## 🚀 Features

- **Smart Recommendations**: TF-IDF based content filtering algorithm
- **Modern UI**: React with Tailwind CSS
- **High Performance**: C++20 backend with REST API
- **Real-time Search**: Filter internships by location, company, role, and more
- **User Profiles**: Student profile management with preferences
- **Shortlist Management**: Save and track internship applications

## 📁 Project Structure

```
InternshipSchemePortal/
├── backend/              # C++ backend server
│   ├── src/             # Source code
│   ├── tests/           # Unit tests
│   └── build.sh/bat     # Build scripts
├── web/                 # React frontend
│   ├── src/            # React components and pages
│   └── public/         # Static assets
└── sample_data/        # Sample CSV data for testing
```

## 🛠️ Technology Stack

### Backend

- **Language**: C++20
- **Framework**: cpp-httplib (REST API)
- **Database**: SQLite3
- **JSON**: nlohmann/json
- **Build System**: CMake

### Frontend

- **Framework**: React 19
- **Build Tool**: Vite
- **Styling**: Tailwind CSS
- **Routing**: React Router
- **Icons**: React Icons

## 📋 Prerequisites

### Backend Requirements

- C++20 compatible compiler (GCC 10+, Clang 11+, MSVC 2019+)
- CMake 3.15+
- SQLite3

### Frontend Requirements

- Node.js 18+ and npm

## 🔧 Installation & Setup

### 1. Clone the Repository

```bash
git clone <your-repo-url>
cd InternshipSchemePortal
```

### 2. Backend Setup

#### Download Third-Party Libraries

```bash
cd backend/src/third_party

# Linux/macOS
curl -L -o json.hpp https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp
curl -L -o httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h

# Windows (PowerShell)
Invoke-WebRequest -Uri "https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp" -OutFile "json.hpp"
Invoke-WebRequest -Uri "https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h" -OutFile "httplib.h"
```

#### Build Backend

**Linux/macOS:**

```bash
cd backend
chmod +x build.sh
./build.sh
```

**Windows:**

```cmd
cd backend
build.bat
```

#### Run Backend

```bash
cd backend/build
./internship_server              # Linux/macOS
internship_server.exe            # Windows
```

Server will start on `http://localhost:8080`

### 3. Frontend Setup

```bash
cd web
npm install
npm run dev
```

Frontend will start on `http://localhost:5173`

For network access (e.g., access from other devices):

- The server is configured to listen on all network interfaces
- Access via `http://<your-ip>:5173`

## 📊 Import Sample Data

Once the backend is running:

```bash
curl -X POST http://localhost:8080/api/v1/internships/import \
  -H "Content-Type: text/csv" \
  --data-binary @sample_data/sample_internships.csv
```

## 🔌 API Endpoints

- `GET /api/v1/health` - Health check
- `GET /api/v1/internships` - List/search internships
- `GET /api/v1/internships/{id}` - Get internship details
- `POST /api/v1/internships/import` - Import CSV data
- `GET /api/v1/recommendations?student_id=X` - Get personalized recommendations
- `POST /api/v1/students` - Create student profile
- `GET /api/v1/students/{id}` - Get student profile
- `POST /api/v1/interactions` - Save/like/apply to internship
- `GET /api/v1/shortlist?student_id=X` - Get saved/applied internships

## 🚢 Deployment

### Backend

Build in Release mode:

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release
```

### Frontend

```bash
cd web
npm run build
# Serve the dist/ folder with your preferred web server
```

## 🧪 Testing

### Backend Tests

```bash
cd backend/tests
./run_tests.sh
```

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📝 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 👥 Authors

- Your Name - Initial work

## 🙏 Acknowledgments

- TF-IDF algorithm for content-based filtering
- cpp-httplib for REST API framework
- nlohmann/json for JSON parsing
- React and Vite teams for excellent developer tools
