#pragma once

#include "kstl/types.hpp"
#include "kstl/memory.hpp"

namespace kstd {
    /// @brief A heap-allocated string_view
    /// @note data is not mutable if capacity() == 0
    class string_view {
    public:
        using iterator = char *;
        using const_iterator = const char *;

        static constexpr size_t npos = size_t(-1);
    private:
        const char *_data = nullptr;
        size_t _size = 0;
    public:
        constexpr size_t size() const noexcept;
      
        constexpr bool has_value() const noexcept; 
        constexpr bool empty() const noexcept;

        constexpr char at(size_t index) const noexcept;

        constexpr char front() const noexcept;

        constexpr char back() const noexcept;
    public:
        constexpr const char* data() const noexcept;
    public:
       constexpr string_view substr(size_t pos, size_t count = npos) const noexcept;

       constexpr bool starts_with(char prefix) const noexcept;
       constexpr bool starts_with(const char *prefix) const noexcept;
       constexpr bool starts_with(const string_view &prefix) const noexcept;

       constexpr bool ends_with(char suffix) const noexcept;
       constexpr bool ends_with(const char *suffix) const noexcept;
       constexpr bool ends_with(const string_view &suffix) const noexcept;

       constexpr bool contains(char c) const noexcept;
       constexpr bool contains(const char *substr) const noexcept;
    public:
       constexpr const_iterator begin() const noexcept;
       constexpr const_iterator end() const noexcept;

       constexpr const_iterator cbegin() const noexcept;
       constexpr const_iterator cend() const noexcept;
    public:
       constexpr string_view& operator=(const char*) noexcept;
       constexpr string_view& operator=(const string_view &s) noexcept;
       constexpr string_view& operator+=(const char*) noexcept;
       constexpr string_view& operator+=(const string_view &s) noexcept;
       constexpr string_view& operator+=(char c) noexcept;

       constexpr string_view& operator=(string_view &&other) noexcept;

       constexpr string_view operator+(const string_view &s) const noexcept;

       constexpr char& operator[](size_t index) noexcept;
       constexpr const char& operator[](size_t index) const noexcept;
    public:
       constexpr string_view();
       constexpr string_view(const char *data);
       constexpr string_view(const char *data, size_t length);
       constexpr string_view(size_t n, char c);

       constexpr string_view(const string_view &s);
       constexpr string_view(string_view &&other);
    public:
       constexpr ~string_view();
    };

    constexpr bool operator==(const string_view &lhs, const string_view &rhs) noexcept;
    constexpr bool operator==(const string_view &lhs, const char *rhs) noexcept;
    constexpr bool operator==(const char *lhs, const string_view &rhs) noexcept;

    constexpr bool operator!=(const string_view &lhs, const string_view &rhs) noexcept;
    constexpr bool operator!=(const string_view &lhs, const char *rhs) noexcept;
    constexpr bool operator!=(const char *lhs, const string_view &rhs) noexcept;
}
