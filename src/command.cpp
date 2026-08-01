#include "../include/command.hpp"
#include "../include/application.hpp"
#include <iostream>
#include <cctype>
#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <climits>

namespace chronicle {

bool isPositiveInteger(const std::string& str, unsigned int& outValue) {
    if (str.empty() || ((!isdigit(str[0])) && (str[0] != '+'))) return false;

    char* p;
    errno = 0;
    long val = strtol(str.c_str(), &p, 10);
    if (errno != 0 || *p != '\0' || val > static_cast<long>(UINT_MAX) || val < 0) return false;
    outValue = static_cast<unsigned int>(val);
    return true;
}

bool isValidUsername(const std::string& username) {
    return !username.empty() && username.size() <= 32;
}

bool isValidEmail(const std::string& email) {
    return !email.empty() && email.size() <= 255;
}

ParseResult parseWorldCommand(const std::string& input, Command& outCommand) {
    // Clear output command
    outCommand = Command{};
    outCommand.type = CommandType::WORLD;

    // Trim input
    std::string trimmed = std::string(StringUtils::trim(input));
    if (trimmed.empty()) {
        return ParseResult::SYNTAX_ERROR;
    }

    // Split by spaces
    std::vector<std::string> tokens = StringUtils::split(trimmed, ' ');
    if (tokens.empty()) {
        return ParseResult::SYNTAX_ERROR;
    }

    // First token should be the command like SPAWN or LIST
    std::string cmd = tokens[0];
    outCommand.subcommand = cmd;

    if (cmd == "SPAWN") {
        // Expected: SPAWN PLAYER <id> <username> <email> (5 tokens total)
        if (tokens.size() != 5) {
            return ParseResult::SYNTAX_ERROR;
        }
        // tokens[1] should be "PLAYER"
        if (tokens[1] != "PLAYER") {
            return ParseResult::SYNTAX_ERROR;
        }
        // tokens[2] = id, tokens[3] = username, tokens[4] = email
        outCommand.args = { tokens[2], tokens[3], tokens[4] };
    } else if (cmd == "LIST") {
        // Expected: LIST PLAYERS (2 tokens total)
        if (tokens.size() != 2) {
            return ParseResult::SYNTAX_ERROR;
        }
        if (tokens[1] != "PLAYERS") {
            return ParseResult::SYNTAX_ERROR;
        }
        // No args
    } else {
        // Unknown world command
        return ParseResult::SYNTAX_ERROR;
    }

    // Store raw input for debugging
    outCommand.raw = input;
    return ParseResult::SUCCESS;
}

ExecResult executeWorldCommand(const Command& command, WorldState& world) {
    if (command.type != CommandType::WORLD) {
        return ExecResult::FAILURE;
    }

    if (command.subcommand == "SPAWN") {
        // Validate args count
        if (command.args.size() != 3) {
            std::cout << "Error: Invalid arguments for SPAWN PLAYER\n";
            return ExecResult::FAILURE;
        }

        // Parse id
        unsigned int id;
        if (!isPositiveInteger(command.args[0], id)) {
            std::cout << "Error: ID must be a positive integer.\n";
            return ExecResult::FAILURE;
        }
        if (id == 0) {
            std::cout << "Error: ID must be positive.\n";
            return ExecResult::FAILURE;
        }

        // Validate username length
        if (!isValidUsername(command.args[1])) {
            std::cout << "Error: username too long (max 32 chars).\n";
            return ExecResult::FAILURE;
        }

        // Validate email length
        if (!isValidEmail(command.args[2])) {
            std::cout << "Error: email too long (max 255 chars).\n";
            return ExecResult::FAILURE;
        }

        // Check if id already exists
        if (world.idExists(id)) {
            std::cout << "Error: ID already exists.\n";
            return ExecResult::FAILURE;
        }

        // Create player and add
        Player player(id, command.args[1], command.args[2]);
        if (world.addPlayer(player)) {
            std::cout << "Spawned.\n";
            return ExecResult::SUCCESS;
        } else {
            std::cout << "Error: Failed to spawn player.\n";
            return ExecResult::FAILURE;
        }
    } else if (command.subcommand == "LIST") {
        const auto& players = world.getPlayers();
        for (const auto& p : players) {
            std::cout << "[" << p.getId() << "] "
                      << p.getUsername() << " <"
                      << p.getEmail() << ">\n";
        }
        std::cout << players.size() << " entities.\n";
        return ExecResult::SUCCESS;
    }

    return ExecResult::FAILURE;
}

} // namespace chronicle