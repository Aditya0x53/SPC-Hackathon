#pragma once

#include "application.hpp"
#include "player.hpp"
#include "world_state.hpp"

namespace chronicle {

ParseResult parseWorldCommand(const std::string& input, Command& outCommand);
ExecResult executeWorldCommand(const Command& command, WorldState& world);

// Helper functions for validation
bool isPositiveInteger(const std::string& str, unsigned int& outValue);
bool isValidUsername(const std::string& username);
bool isValidEmail(const std::string& email);

} // namespace chronicle