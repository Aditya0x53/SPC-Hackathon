#include "../include/application.hpp"
#include "../include/command.hpp"
#include "../include/world_state.hpp"
#include <iostream>
#include <string>
#include <string_view>


AppState handle_system_command(std::string_view command) {
    if (command == ".quit") {
        return AppState::QUIT;
    }

    if (command == ".help") {
        std::cout << "  .quit       Shut down the world engine\n"
                  << "  .help       Show this message\n"
                  << "  .version    Show engine version\n"
                  << "  .status     Show world status\n";
        return AppState::RUNNING;
    }

    if (command == ".version") {
        std::cout << "Chronicle v0.1 — Ironhold World Engine\n";
        return AppState::RUNNING;
    }

    if (command == ".status") {
        // TODO: Could show actual world status, but for now keep as per M1 spec
        std::cout << "World: offline\n";
        return AppState::RUNNING;
    }

    std::cout << "Unknown command. Type '.help' for a list of valid commands.\n";
    return AppState::UNKNOWN;
}

int main() {
    InputBuffer buffer;
    std::string line;
    WorldState world;  // Our in-memory world state


    while (true) {
        std::cout << "ironhold> " << std::flush;

        if (!std::getline(std::cin, line)) {

            break;
        }

        buffer.set_input(line);
        if (buffer.is_empty()) {
            continue;
        }

        std::string_view cmd = buffer.get_command();


        if (!cmd.empty() && cmd.front() == '.'){
            AppState state = handle_system_command(cmd);
            if (state == AppState::QUIT) {
                break;
            }
        }
        else {
            // Handle WORLD command
            Command parsedCmd;
            ParseResult parseResult = chronicle::parseWorldCommand(std::string(cmd), parsedCmd);
            if (parseResult == ParseResult::SUCCESS) {
                ExecResult execResult = chronicle::executeWorldCommand(parsedCmd, world);
                if (execResult == ExecResult::FAILURE) {
                    // Error already printed inside executeWorldCommand
                    // Optionally we could add a generic message
                }
            } else {
                std::cout << "Error: Invalid command syntax.\n";
                std::cout << "Usage: SPAWN PLAYER <id> <username> <email>\n";
                std::cout << "       LIST PLAYERS\n";
            }
        }
    }

    return 0;
}