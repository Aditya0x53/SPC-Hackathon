#include "../include/world_state.hpp"

bool WorldState::addPlayer(const Player& player) {
    if (idExists(player.getId())) {
        return false;
    }
    players_.push_back(player);
    return true;
}

const std::vector<Player>& WorldState::getPlayers() const {
    return players_;
}

bool WorldState::idExists(unsigned int id) const {
    return std::any_of(players_.begin(), players_.end(),
        [id](const Player& p) { return p.getId() == id; });
}

size_t WorldState::getPlayerCount() const {
    return players_.size();
}