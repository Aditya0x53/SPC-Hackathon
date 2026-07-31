#pragma once

#include <string>
#include <string_view>


enum class AppState {
    RUNNING,
    QUIT,
    UNKNOWN
};


class StringUtils {
public:
    static std::string_view trim(std::string_view str) {
        const auto start = str.find_first_not_of(" \t\n\r\f\v");
        if (start == std::string_view::npos) {
            return {};
        }
        const auto end = str.find_last_not_of(" \t\n\r\f\v");
        return str.substr(start, end - start + 1);
    }
};


class InputBuffer {
private:
    std::string raw_buffer;
    size_t history_count{0};

public:
    InputBuffer() = default;

    void set_input(std::string_view input) {
        raw_buffer = std::string(StringUtils::trim(input));
        if (!raw_buffer.empty()) {
            history_count++;
        }
    }

    [[nodiscard]] std::string_view get_command() const {
        return raw_buffer;
    }

    [[nodiscard]] size_t get_history_size() const {
        return history_count;
    }

    [[nodiscard]] bool is_empty() const {
        return raw_buffer.empty();
    }
};
