#pragma once

#include <string>
#include <string_view>

class Player {
public:
    Player() = default;
    Player(unsigned int id, std::string_view username, std::string_view email);

    // Getters
    [[nodiscard]] unsigned int getId() const;
    [[nodiscard]] const std::string& getUsername() const;
    [[nodiscard]] const std::string& getEmail() const;

    // Validation
    static bool isValidUsernameLength(std::string_view username);
    static bool isValidEmailLength(std::string_view email);

private:
    unsigned int id_{0};
    std::string username_;
    std::string email_;
};