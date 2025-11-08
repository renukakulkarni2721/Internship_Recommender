#pragma once

#include "BaseRepository.h"
#include <vector>
#include "../models/Student.h"
#include "../db/Database.h"

namespace repos
{
    class StudentRepository : public BaseRepository<models::Student>
    {
    public:
        StudentRepository(db::Database &db) : BaseRepository(db, "students") {}

        std::optional<models::Student> findById(int id) override
        {
            auto stmt = db.prepare("SELECT * FROM students WHERE id = ?");
            stmt->bindInt(1, id);
            if (stmt->step())
            {
                return parseStudent(*stmt);
            }
            return std::nullopt;
        }

        std::vector<models::Student> findAll() override
        {
            auto stmt = db.prepare("SELECT * FROM students");
            std::vector<models::Student> students;
            while (stmt->step())
            {
                students.push_back(parseStudent(*stmt));
            }
            return students;
        }

        int create(const models::Student &student) override
        {
            auto stmt = db.prepare(
                "INSERT INTO students (name, email, major, gpa, skills) "
                "VALUES (?, ?, ?, ?, ?)");

            stmt->bindString(1, student.getName());
            stmt->bindString(2, student.getEmail());
            stmt->bindString(3, student.getMajor());
            stmt->bindDouble(4, student.getGpa());
            stmt->bindString(5, student.getSkills());
            stmt->execute();

            return static_cast<int>(db.lastInsertRowId());
        }

        bool update(const models::Student &student) override
        {
            auto stmt = db.prepare("UPDATE students SET name = ?, email = ?, major = ?, gpa = ?, skills = ? WHERE id = ?");
            stmt->bindString(1, student.getName());
            stmt->bindString(2, student.getEmail());
            stmt->bindString(3, student.getMajor());
            stmt->bindDouble(4, student.getGpa());
            stmt->bindString(5, student.getSkills());
            stmt->bindInt(6, student.getId());
            return stmt->execute();
        }

    private:
        models::Student parseStudent(db::Database::Statement &stmt)
        {
            int id = stmt.getInt(0);
            std::string name = stmt.getString(1);
            std::string email = stmt.getString(2);
            std::string major = stmt.getString(3);
            double gpa = stmt.getDouble(4);
            std::string skills = stmt.getString(5);
            return models::Student(id, name, email, major, gpa, skills);
        }
    };
}
