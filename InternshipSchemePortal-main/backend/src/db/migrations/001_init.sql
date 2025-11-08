-- Database schema for Internship Recommender

-- Students table
CREATE TABLE IF NOT EXISTS students (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL,
    edu_level TEXT,
    location TEXT,
    skills_json TEXT,
    prefs_json TEXT,
    created_at TEXT DEFAULT CURRENT_TIMESTAMP
);

-- Internships table
CREATE TABLE IF NOT EXISTS internships (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    title TEXT NOT NULL,
    company TEXT NOT NULL,
    location TEXT,
    mode TEXT,
    stipend_min INTEGER DEFAULT 0,
    stipend_max INTEGER DEFAULT 0,
    duration_weeks INTEGER DEFAULT 0,
    posted_at TEXT DEFAULT CURRENT_TIMESTAMP,
    description TEXT,
    tags_json TEXT,
    rating REAL DEFAULT 0.0,
    source_url TEXT
);

-- Interactions table (saved, applied, liked)
CREATE TABLE IF NOT EXISTS interactions (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    student_id INTEGER NOT NULL,
    internship_id INTEGER NOT NULL,
    saved INTEGER DEFAULT 0,
    applied INTEGER DEFAULT 0,
    liked INTEGER DEFAULT 0,
    note TEXT,
    updated_at TEXT DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (student_id) REFERENCES students(id) ON DELETE CASCADE,
    FOREIGN KEY (internship_id) REFERENCES internships(id) ON DELETE CASCADE,
    UNIQUE(student_id, internship_id)
);

-- Settings table for configuration
CREATE TABLE IF NOT EXISTS settings (
    key TEXT PRIMARY KEY,
    val TEXT
);

-- Create indexes
CREATE INDEX IF NOT EXISTS idx_internships_location ON internships(location);
CREATE INDEX IF NOT EXISTS idx_internships_mode ON internships(mode);
CREATE INDEX IF NOT EXISTS idx_internships_posted ON internships(posted_at);
CREATE INDEX IF NOT EXISTS idx_interactions_student ON interactions(student_id);
CREATE INDEX IF NOT EXISTS idx_interactions_internship ON interactions(internship_id);

-- Insert default settings
INSERT OR IGNORE INTO settings (key, val) VALUES ('weight_text', '0.4');
INSERT OR IGNORE INTO settings (key, val) VALUES ('weight_location', '0.2');
INSERT OR IGNORE INTO settings (key, val) VALUES ('weight_stipend', '0.15');
INSERT OR IGNORE INTO settings (key, val) VALUES ('weight_recency', '0.15');
INSERT OR IGNORE INTO settings (key, val) VALUES ('weight_rating', '0.1');
