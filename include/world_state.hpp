#pragma once

#include <vector>
#include <string>
#include <memory>
#include "player.hpp"
#include "pager.hpp"

class WorldState {
public:
    explicit WorldState(const std::string& db_filename = "");

    bool addPlayer(const Player& player);
    [[nodiscard]] std::vector<Player> getPlayers();
    [[nodiscard]] bool idExists(uint32_t id);
    [[nodiscard]] size_t getPlayerCount() const;
    [[nodiscard]] size_t getPageCount() const;
    [[nodiscard]] bool isPersistent() const { return pager_ != nullptr; }
    [[nodiscard]] const std::string& getFilename() const { return filename_; }

    void flush();

private:
    uint8_t* entity_slot(size_t index);

    std::string filename_;
    std::unique_ptr<Pager> pager_;
    size_t num_entities_{0};
};