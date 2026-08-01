#include "../include/player.hpp"

Player::Player(unsigned int id, std::string_view username, std::string_view email)
    : id_(id)
    , username_(username)
    , email_(email)
{
}

unsigned int Player::getId() const {
    return id_;
}

const std::string& Player::getUsername() const {
    return username_;
}

const std::string& Player::getEmail() const {
    return email_;
}

bool Player::isValidUsernameLength(std::string_view username) {
    return !username.empty() && username.size() <= 32;
}

bool Player::isValidEmailLength(std::string_view email) {
    return !email.empty() && email.size() <= 255;
}