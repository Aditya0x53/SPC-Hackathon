#include "../include/world_state.hpp"

WorldState::WorldState(const std::string& db_filename)
    : filename_(db_filename)
{
    if (!filename_.empty()) {
        pager_ = std::make_unique<Pager>(filename_);
        num_entities_ = pager_->get_file_length() / RECORD_SIZE;
    }
}

uint8_t* WorldState::entity_slot(size_t index) {
    if (!pager_) return nullptr;

    size_t page_num = index / ENTITIES_PER_PAGE;
    Page* page = pager_->get_page(page_num);
    if (!page) return nullptr;

    size_t row_offset = index % ENTITIES_PER_PAGE;
    size_t byte_offset = row_offset * RECORD_SIZE;
    return page->data + byte_offset;
}

bool WorldState::addPlayer(const Player& player) {
    if (idExists(player.getId())) {
        return false;
    }

    if (pager_) {
        if (num_entities_ >= MAX_ENTITIES) {
            return false;
        }
        uint8_t* slot = entity_slot(num_entities_);
        player.serialize(slot);

        size_t page_num = num_entities_ / ENTITIES_PER_PAGE;
        Page* page = pager_->get_page(page_num);
        if (page) {
            page->is_dirty = true;
        }
        num_entities_++;
    }
    return true;
}

std::vector<Player> WorldState::getPlayers() {
    std::vector<Player> result;
    if (pager_) {
        for (size_t i = 0; i < num_entities_; ++i) {
            uint8_t* slot = entity_slot(i);
            if (slot) {
                result.push_back(Player::deserialize(slot));
            }
        }
    }
    return result;
}

bool WorldState::idExists(uint32_t id) {
    if (pager_) {
        for (size_t i = 0; i < num_entities_; ++i) {
            uint8_t* slot = entity_slot(i);
            if (slot) {
                Player p = Player::deserialize(slot);
                if (p.getId() == id) return true;
            }
        }
    }
    return false;
}

size_t WorldState::getPlayerCount() const {
    return num_entities_;
}

size_t WorldState::getPageCount() const {
    if (num_entities_ == 0) return 0;
    return (num_entities_ + ENTITIES_PER_PAGE - 1) / ENTITIES_PER_PAGE;
}

void WorldState::flush() {
    if (pager_) {
        pager_->close();
    }
}