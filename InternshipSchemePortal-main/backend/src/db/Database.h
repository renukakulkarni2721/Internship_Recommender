#pragma once

#include <string>
#include <vector>
#include <memory>
#include <sqlite3.h>
#include <stdexcept>
#include <functional>

namespace db
{

    /**
     * RAII wrapper for SQLite database
     * Demonstrates: RAII, encapsulation, method overloading
     */
    class Database
    {
    public:
        explicit Database(const std::string &dbPath);
        ~Database();

        // Delete copy, allow move
        Database(const Database &) = delete;
        Database &operator=(const Database &) = delete;
        Database(Database &&other) noexcept;
        Database &operator=(Database &&other) noexcept;

        // Execute SQL without results - method overloading
        void execute(const std::string &sql);

        // Execute SQL with callback for each row
        void execute(const std::string &sql,
                     std::function<void(sqlite3_stmt *)> callback);

        // Prepared statement helpers
        class Statement
        {
        public:
            explicit Statement(sqlite3 *db, const std::string &sql);
            ~Statement();

            Statement(const Statement &) = delete;
            Statement &operator=(const Statement &) = delete;

            void bind(int index, int value);
            void bind(int index, const std::string &value);
            void bind(int index, double value);
            void bindNull(int index);

            bool step();
            void reset();

            int getInt(int col) const;
            std::string getString(int col) const;
            double getDouble(int col) const;

            sqlite3_stmt *get() { return stmt_; }

        private:
            sqlite3_stmt *stmt_;
        };

        std::unique_ptr<Statement> prepare(const std::string &sql);

        // Transaction support
        void beginTransaction();
        void commit();
        void rollback();

        // Get last insert rowid
        long long lastInsertRowId() const;

        sqlite3 *get() { return db_; }

    private:
        sqlite3 *db_;
    };

} // namespace db
