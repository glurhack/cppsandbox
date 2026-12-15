#pragma once

#include <print>
#include <utility>

/**
 *
 * @tparam T Dummy template to test how the template argument is actually interpreted
 */
template <typename T>
class t_test;

/**
 * Custom memory allocator
 * @param size
 * @return
 */

struct Struct
{
    template <typename T>
    Struct(T &&val) : m_v{std::forward<T>(val)}
    {
        /*std::println("Template Constructing S {}", m_v);*/
    }

    Struct(std::string val) : m_v{std::move(val)}
    {
        /*std::println("Constructing S {}", m_v);*/
    }

    Struct(Struct const &other) : m_v{other.m_v} { std::println("Copy Constructing S {}", m_v); }
    Struct(Struct &&other) noexcept : m_v{std::move(other.m_v)} { std::println("Move Constructing S {}", m_v); }

    Struct &operator=(Struct const &other)
    {
        m_v = other.m_v;
        std::println("Copy assign S {}", m_v);
        return *this;
    }

    Struct &operator=(Struct &&other) noexcept
    {
        m_v = std::move(other.m_v);
        std::println("Move assign S {}", m_v);
        return *this;
    }
    virtual ~Struct() = default;

    [[nodiscard]] std::size_t size() const { return m_v.size(); }
    std::string m_v;
};
