#pragma once

#include <string>
#include <string_view>
#include <cstdint>

class Player {
public:
    Player() = default;
    Player(unsigned int id, std::string_view username, std::string_view email);

    [[nodiscard]] unsigned int getId() const;
    [[nodiscard]] const std::string& getUsername() const;
    [[nodiscard]] const std::string& getEmail() const;

    static bool isValidUsernameLength(std::string_view username);
    static bool isValidEmailLength(std::string_view email);
    void serialize(uint8_t* dest) const;
    static Player deserialize(const uint8_t* src);


private:
    unsigned int id_{0};
    std::string username_;
    std::string email_;
};