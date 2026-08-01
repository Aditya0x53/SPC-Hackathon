#pragma once

#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include "player.hpp"

class WorldState {
public:
    WorldState() = default;

    bool addPlayer(const Player& player);

    // Get all players
    [[nodiscard]] const std::vector<Player>& getPlayers() const;


    [[nodiscard]] bool idExists(unsigned int id) const;


    [[nodiscard]] size_t getPlayerCount() const;

private:
    std::vector<Player> players_;
};