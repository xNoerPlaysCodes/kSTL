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
    char null_terminator = '\0';

    bool streq_2n(const char *s1, const char *s2, size_t s1_len, size_t s2_len);

    string_view::string_view() {}

    string_view::string_view(const char *data) {
        this->_size = strlen(data);
        this->_data = data;
    }

    string_view::string_view(const char *data, size_t length) {
        this->_size = length;
        this->_data = data;
    }

    size_t string_view::size() const noexcept {
        return this->_size;
    }

    const char* string_view::data() const noexcept {
        if (this->_size == 0) {
            // pwease don't modify it :3
            return &null_terminator;
        }
        return this->_data;
    }
    
    bool string_view::has_value() const noexcept {
        return this->_data != nullptr && this->_size > 0;
    }

    bool string_view::empty() const noexcept {
        return this->_size == 0;
    }

    char string_view::at(size_t index) const noexcept {
        if (index >= this->_size) {
            kstl_globals::g_init_data.panic();
        }

        return this->_data[index];
    }

    char string_view::front() const noexcept {
        if (0 >= this->_size) {
            kstl_globals::g_init_data.panic();
        }

        return this->_data[0];
    }

    char string_view::back() const noexcept {
        if (this->_size - 1 < 0) {
            kstl_globals::g_init_data.panic();
        }

        return this->_data[this->_size - 1];
    }

    bool string_view::starts_with(char prefix) const noexcept {
        if (this->_data == nullptr || this->_size == 0) {
            return false;
        }

        return this->_data[0] == prefix;
    }
    
    bool string_view::starts_with(const char *prefix) const noexcept {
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

    bool string_view::starts_with(const string_view &prefix) const noexcept {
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

    bool string_view::ends_with(char suffix) const noexcept {
        if (this->_data == nullptr || this->_size == 0) {
            return false;
        }

        return this->_data[this->_size - 1] == suffix;
    }

    bool string_view::ends_with(const char *suffix) const noexcept {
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

    bool string_view::ends_with(const string_view &suffix) const noexcept {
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

    bool string_view::contains(char target) const noexcept {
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

    bool string_view::contains(const char *target) const noexcept {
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

    string_view::const_iterator string_view::begin() const noexcept {
        return this->_data;
    }

    string_view::const_iterator string_view::end() const noexcept {
        return this->_data + this->_size;
    }

    string_view::const_iterator string_view::cbegin() const noexcept {
        return const_iterator(this->_data);
    }

    string_view::const_iterator string_view::cend() const noexcept {
        return const_iterator(this->_data + this->_size);
    }

    string_view& string_view::operator=(const char* s) noexcept {
        this->_data = s;
        this->_size = strlen(s);
        return *this;
    }

    string_view& string_view::operator=(const string_view &s) noexcept {
        this->_data = s._data;
        this->_size = s._size;
        return *this;
    }

    string_view& string_view::operator=(string_view &&other) noexcept {
        this->_data = other._data;
        this->_size = other._size;

        other._size = 0;
        other._data = nullptr;
        return *this;
    }

    string_view::string_view(const string_view &s) {
        this->_size = s._size;
        this->_data = s._data;
    }

    string_view::string_view(string_view &&other) {
        this->_data = other._data;
        this->_size = other._size;

        other._data = nullptr;
        other._size = 0;
    }

    string_view::~string_view() {}

    bool operator==(const string_view &lhs, const string_view &rhs) noexcept {
        return streq_2n(lhs.data(), rhs.data(), lhs.size(), rhs.size());
    }

    bool operator==(const string_view &lhs, const char *rhs) noexcept {
        return streq_2n(lhs.data(), rhs, lhs.size(), strlen(rhs));
    }

    bool operator==(const char *lhs, const string_view &rhs) noexcept {
        return streq_2n(rhs.data(), lhs, rhs.size(), strlen(lhs));
    }

    bool operator!=(const string_view &lhs, const string_view &rhs) noexcept {
        return !operator==(lhs, rhs);
    }

    bool operator!=(const string_view &lhs, const char *rhs) noexcept {
        return !operator==(lhs, rhs);
    }

    bool operator!=(const char *lhs, const string_view &rhs) noexcept {
        return !operator==(lhs, rhs);
    }
}
