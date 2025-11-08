#include "Database.h"
#include "../utils/Logger.h"
#include <cstring>

namespace db
{

    Database::Database(const std::string &dbPath) : db_(nullptr)
    {
        int rc = sqlite3_open(dbPath.c_str(), &db_);
        if (rc != SQLITE_OK)
        {
            std::string error = "Cannot open database: " + std::string(sqlite3_errmsg(db_));
            sqlite3_close(db_);
            throw std::runtime_error(error);
        }

        // Enable foreign keys
        execute("PRAGMA foreign_keys = ON");

        utils::Logger::getInstance().info("Database opened: " + dbPath);
    }

    Database::~Database()
    {
        if (db_)
        {
            sqlite3_close(db_);
            db_ = nullptr;
        }
    }

    Database::Database(Database &&other) noexcept : db_(other.db_)
    {
        other.db_ = nullptr;
    }

    Database &Database::operator=(Database &&other) noexcept
    {
        if (this != &other)
        {
            if (db_)
            {
                sqlite3_close(db_);
            }
            db_ = other.db_;
            other.db_ = nullptr;
        }
        return *this;
    }

    void Database::execute(const std::string &sql)
    {
        char *errMsg = nullptr;
        int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg);

        if (rc != SQLITE_OK)
        {
            std::string error = "SQL error: " + std::string(errMsg);
            sqlite3_free(errMsg);
            throw std::runtime_error(error);
        }
    }

    void Database::execute(const std::string &sql,
                           std::function<void(sqlite3_stmt *)> callback)
    {
        sqlite3_stmt *stmt;
        int rc = sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr);

        if (rc != SQLITE_OK)
        {
            throw std::runtime_error("Failed to prepare statement: " +
                                     std::string(sqlite3_errmsg(db_)));
        }

        while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
        {
            callback(stmt);
        }

        sqlite3_finalize(stmt);

        if (rc != SQLITE_DONE)
        {
            throw std::runtime_error("SQL execution error: " +
                                     std::string(sqlite3_errmsg(db_)));
        }
    }

    std::unique_ptr<Database::Statement> Database::prepare(const std::string &sql)
    {
        return std::make_unique<Statement>(db_, sql);
    }

    void Database::beginTransaction()
    {
        execute("BEGIN TRANSACTION");
    }

    void Database::commit()
    {
        execute("COMMIT");
    }

    void Database::rollback()
    {
        execute("ROLLBACK");
    }

    long long Database::lastInsertRowId() const
    {
        return sqlite3_last_insert_rowid(db_);
    }

    // Statement implementation
    Database::Statement::Statement(sqlite3 *db, const std::string &sql) : stmt_(nullptr)
    {
        int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt_, nullptr);
        if (rc != SQLITE_OK)
        {
            throw std::runtime_error("Failed to prepare statement: " +
                                     std::string(sqlite3_errmsg(db)));
        }
    }

    Database::Statement::~Statement()
    {
        if (stmt_)
        {
            sqlite3_finalize(stmt_);
        }
    }

    void Database::Statement::bind(int index, int value)
    {
        sqlite3_bind_int(stmt_, index, value);
    }

    void Database::Statement::bind(int index, const std::string &value)
    {
        sqlite3_bind_text(stmt_, index, value.c_str(), -1, SQLITE_TRANSIENT);
    }

    void Database::Statement::bind(int index, double value)
    {
        sqlite3_bind_double(stmt_, index, value);
    }

    void Database::Statement::bindNull(int index)
    {
        sqlite3_bind_null(stmt_, index);
    }

    bool Database::Statement::step()
    {
        int rc = sqlite3_step(stmt_);
        if (rc == SQLITE_ROW)
        {
            return true;
        }
        else if (rc == SQLITE_DONE)
        {
            return false;
        }
        else
        {
            throw std::runtime_error("Step error: " +
                                     std::string(sqlite3_errmsg(sqlite3_db_handle(stmt_))));
        }
    }

    void Database::Statement::reset()
    {
        sqlite3_reset(stmt_);
    }

    int Database::Statement::getInt(int col) const
    {
        return sqlite3_column_int(stmt_, col);
    }

    std::string Database::Statement::getString(int col) const
    {
        const char *text = reinterpret_cast<const char *>(sqlite3_column_text(stmt_, col));
        return text ? std::string(text) : "";
    }

    double Database::Statement::getDouble(int col) const
    {
        return sqlite3_column_double(stmt_, col);
    }

} // namespace db
