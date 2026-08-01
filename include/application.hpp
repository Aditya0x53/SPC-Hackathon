#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <optional>


enum class AppState {
    RUNNING,
    QUIT,
    UNKNOWN
};


enum class CommandType {
    WORLD,
    SYSTEM
};


enum class ParseResult {
    SUCCESS,
    SYNTAX_ERROR
};


enum class ExecResult {
    SUCCESS,
    FAILURE
};


struct Command {
    CommandType type;
    std::string raw; // original input
    // For WORLD commands: we can store subcommand and args
    std::string subcommand; // e.g., "SPAWN", "LIST"
    std::vector<std::string> args; // tokenized arguments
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

    static std::vector<std::string> split(std::string_view str, char delimiter = ' ') {
        std::vector<std::string> tokens;
        size_t start = 0;
        size_t end = str.find(delimiter);
        while (end != std::string_view::npos) {
            if (start != end) { // avoid empty tokens
                tokens.push_back(std::string(str.substr(start, end - start)));
            }
            start = end + 1;
            end = str.find(delimiter, start);
        }
        if (start < str.length()) {
            tokens.push_back(std::string(str.substr(start)));
        }
        return tokens;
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