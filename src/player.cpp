#include "../include/player.hpp"
#include <cstring>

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
void Player::serialize(uint8_t* dest) const{
    std::memset(dest,0,291);
    std::memcpy(dest,&id_,sizeof(uint32_t));


    size_t user_len = std::min(username_.size(), static_cast<size_t>(32));
    std::memcpy(dest + 4, username_.data(), user_len);


    size_t email_len = std::min(email_.size(), static_cast<size_t>(255));
    std::memcpy(dest + 36, email_.data(), email_len);
}

Player Player::deserialize(const uint8_t* src) {
    uint32_t id = 0;
    std::memcpy(&id, src, sizeof(uint32_t));

    char user_buf[33]{0};
    std::memcpy(user_buf, src + 4, 32);

    char email_buf[256]{0};
    std::memcpy(email_buf, src + 36, 255);

    return Player(id, std::string(user_buf), std::string(email_buf));
}


   