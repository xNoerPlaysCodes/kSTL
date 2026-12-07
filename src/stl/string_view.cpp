#include "kstl/string_view.hpp"
#include "kstl/algorithm.hpp"
#include "kstl/runtime.hpp"
#include "kstl/string.hpp"

namespace kstl_globals {
    extern kstd::rt_init g_init_data;
    extern void* (*malloc)(size_t);
    extern void (*free)(void*);
}

namespace kstd {
    static char null_terminator = '\0';

    constexpr bool streq_2n(const char *s1, const char *s2, size_t s1_len, size_t s2_len);

    constexpr string_view::string_view() {}

    constexpr string_view::string_view(const char *data)
        : _data(data)
        , _size(strlen(data))
    {}

    constexpr string_view::string_view(const char *data, size_t length)
        : _data(data)
        , _size(length)
    {}

    constexpr size_t string_view::size() const noexcept {
        return this->_size;
    }

    constexpr const char* string_view::data() const noexcept {
        if (this->_size == 0) {
            // pwease don't modify it :3
            return &null_terminator;
        }
        return this->_data;
    }
    
    constexpr bool string_view::has_value() const noexcept {
        return this->_data != nullptr && this->_size > 0;
    }

    constexpr bool string_view::empty() const noexcept {
        return this->_size == 0;
    }

    constexpr char string_view::at(size_t index) const noexcept {
        if (index >= this->_size) {
            kstl_globals::g_init_data.panic();
        }

        return this->_data[index];
    }

    constexpr char string_view::front() const noexcept {
        if (0 >= this->_size) {
            kstl_globals::g_init_data.panic();
        }

        return this->_data[0];
    }

    constexpr char string_view::back() const noexcept {
        if (this->_size - 1 < 0) {
            kstl_globals::g_init_data.panic();
        }

        return this->_data[this->_size - 1];
    }

    constexpr bool string_view::starts_with(char prefix) const noexcept {
        if (this->_data == nullptr || this->_size == 0) {
            return false;
        }

        return this->_data[0] == prefix;
    }
    
    constexpr bool string_view::starts_with(const char *prefix) const noexcept {
        size_t len = strlen(prefix);
        if (this->_data == nullptr || this->_size < len) {
            return false;
        }

        for (size_t i = 0; i < len; ++i) {
            if (prefix[i] != this->_data[i]) {
                return false;
            }
        }

        return true;
    }

    constexpr bool string_view::starts_with(const string_view &prefix) const noexcept {
        size_t len = prefix._size;
        if (this->_data == nullptr || this->_size < len) {
            return false;
        }

        for (size_t i = 0; i < len; ++i) {
            if (prefix[i] != this->_data[i]) {
                return false;
            }
        }

        return true;
    }

    constexpr bool string_view::ends_with(char suffix) const noexcept {
        if (this->_data == nullptr || this->_size == 0) {
            return false;
        }

        return this->_data[this->_size - 1] == suffix;
    }

    constexpr bool string_view::ends_with(const char *suffix) const noexcept {
        size_t suffix_len = strlen(suffix); 
        if (this->_data == nullptr || this->_size < suffix_len) {
            return false;
        }


        size_t j = 0;
        for (size_t i = this->_size - suffix_len; i < this->_size && j < suffix_len; ++i && ++j) {
            if (this->_data[i] != suffix[j]) {
                return false;
            }
        }

        return true;
    }

    constexpr bool string_view::ends_with(const string_view &suffix) const noexcept {
        size_t suffix_len = suffix._size; 
        if (this->_data == nullptr || this->_size < suffix_len) {
            return false;
        }


        size_t j = 0;
        for (size_t i = this->_size - suffix_len; i < this->_size && j < suffix_len; ++i && ++j) {
            if (this->_data[i] != suffix[j]) {
                return false;
            }
        }

        return true;
    }

    constexpr bool string_view::contains(char target) const noexcept {
        if (this->_data == nullptr || this->_size == 0) {
            return false;
        }

        for (size_t i = 0; i < this->_size; ++i) {
            if (this->_data[i] == target) {
                return true;
            }
        }

        return false;
    }

    constexpr bool string_view::contains(const char *target) const noexcept {
        if (this->_data == nullptr || this->_size == 0 ) {
            return false;
        }

        size_t target_len = strlen(target);

        if (target_len == 0) {
            // TODO: Verify this behaviour with the Standard
            return true;
        }

        // abc << 3
        // abcdefghi
        //   ^    

        for (size_t i = 0; i + target_len <= this->_size; ++i) {
            size_t accumulated_equals = 0;
            for (size_t j = 0; j < target_len; ++j) {
                if (target[j] == this->_data[i + j]) {
                    ++accumulated_equals;
                }
            }

            if (accumulated_equals == target_len) {
                return true;
            }
        }

        return false;
    }

    constexpr string_view::const_iterator string_view::begin() const noexcept {
        return this->_data;
    }

    constexpr string_view::const_iterator string_view::end() const noexcept {
        return this->_data + this->_size;
    }

    constexpr string_view::const_iterator string_view::cbegin() const noexcept {
        return const_iterator(this->_data);
    }

    constexpr string_view::const_iterator string_view::cend() const noexcept {
        return const_iterator(this->_data + this->_size);
    }

    constexpr string_view& string_view::operator=(const char* s) noexcept {
        this->_data = s;
        this->_size = strlen(s);
        return *this;
    }

    constexpr string_view& string_view::operator=(const string_view &s) noexcept {
        this->_data = s._data;
        this->_size = s._size;
        return *this;
    }

    constexpr string_view& string_view::operator=(string_view &&other) noexcept {
        this->_data = other._data;
        this->_size = other._size;

        other._size = 0;
        other._data = nullptr;
        return *this;
    }

    constexpr string_view::string_view(const string_view &s)
        : _data(s._data)
        , _size(s._size)
    {}

    constexpr string_view::string_view(string_view &&other)
        : _data(other._data)
        , _size(other._size)
    {
        other._data = nullptr;
        other._size = 0;
    }

    constexpr string_view::~string_view() {}

    constexpr bool operator==(const string_view &lhs, const string_view &rhs) noexcept {
        return streq_2n(lhs.data(), rhs.data(), lhs.size(), rhs.size());
    }

    constexpr bool operator==(const string_view &lhs, const char *rhs) noexcept {
        return streq_2n(lhs.data(), rhs, lhs.size(), strlen(rhs));
    }

    constexpr bool operator==(const char *lhs, const string_view &rhs) noexcept {
        return streq_2n(rhs.data(), lhs, rhs.size(), strlen(lhs));
    }

    constexpr bool operator!=(const string_view &lhs, const string_view &rhs) noexcept {
        return !operator==(lhs, rhs);
    }

    constexpr bool operator!=(const string_view &lhs, const char *rhs) noexcept {
        return !operator==(lhs, rhs);
    }

    constexpr bool operator!=(const char *lhs, const string_view &rhs) noexcept {
        return !operator==(lhs, rhs);
    }
}
