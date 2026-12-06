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
        size_t size() const noexcept;
      
        bool has_value() const noexcept; 
        bool empty() const noexcept;

        char at(size_t index) const noexcept;

        char front() const noexcept;

        char back() const noexcept;
    public:
        const char* data() const noexcept;
    public:
        string_view substr(size_t pos, size_t count = npos) const noexcept;

        bool starts_with(char prefix) const noexcept;
        bool starts_with(const char *prefix) const noexcept;
        bool starts_with(const string_view &prefix) const noexcept;

        bool ends_with(char suffix) const noexcept;
        bool ends_with(const char *suffix) const noexcept;
        bool ends_with(const string_view &suffix) const noexcept;

        bool contains(char c) const noexcept;
        bool contains(const char *substr) const noexcept;
    public:
        const_iterator begin() const noexcept;
        const_iterator end() const noexcept;

        const_iterator cbegin() const noexcept;
        const_iterator cend() const noexcept;
    public:
        string_view& operator=(const char*) noexcept;
        string_view& operator=(const string_view &s) noexcept;
        string_view& operator+=(const char*) noexcept;
        string_view& operator+=(const string_view &s) noexcept;
        string_view& operator+=(char c) noexcept;

        string_view& operator=(string_view &&other) noexcept;

        string_view operator+(const string_view &s) const noexcept;

        char& operator[](size_t index) noexcept;
        const char& operator[](size_t index) const noexcept;
    public:
        string_view();
        string_view(const char *data);
        string_view(const char *data, size_t length);
        string_view(size_t n, char c);

        string_view(const string_view &s);
        string_view(string_view &&other);
    public:
        ~string_view();
    };

    bool operator==(const string_view &lhs, const string_view &rhs) noexcept;
    bool operator==(const string_view &lhs, const char *rhs) noexcept;
    bool operator==(const char *lhs, const string_view &rhs) noexcept;

    bool operator!=(const string_view &lhs, const string_view &rhs) noexcept;
    bool operator!=(const string_view &lhs, const char *rhs) noexcept;
    bool operator!=(const char *lhs, const string_view &rhs) noexcept;

    size_t strlen(const char *s);
    char* strcpy(char *__restrict dst, char *__restrict src);
    char* strncpy(char *__restrict dst, const char *__restrict src, size_t dest_size);
    bool streq(const char *s1, const char *s2);

    // TODO: Implement these two
    int stoi(const string_view &s);
    string_view to_string_view(int v);

    void memcpy(void *__restrict dst, const void *__restrict src, size_t bytes);
    void memset(void *s, int c, size_t n);
}
