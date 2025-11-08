#pragma once

#include <memory>
#include <vector>
#include <optional>
#include <stdexcept>

namespace repos
{

    /**
     * Abstract base repository interface
     * Demonstrates: Abstract base class, polymorphism through virtual functions
     */
    template <typename T>
    class IRepository
    {
    public:
        virtual ~IRepository() = default;

        // Pure virtual CRUD methods
        virtual std::optional<T> findById(int id) = 0;
        virtual std::vector<T> findAll() = 0;
        virtual int create(const T &entity) = 0;
        virtual void update(const T &entity) = 0;
        virtual void remove(int id) = 0;
        virtual int count() = 0;
    };

} // namespace repos
