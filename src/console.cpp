#include "../include/application.hpp"
#include "../include/command.hpp"
#include "../include/world_state.hpp"
#include <iostream>
#include <string>
#include <string_view>

AppState handle_system_command(std::string_view command, WorldState& world)
{
    if (command == ".quit")
    {
        world.flush();
        return AppState::QUIT;
    }

    if (command == ".help")
    {
        std::cout << "  .quit       Shut down the world engine\n"
                  << "  .help       Show this message\n"
                  << "  .version    Show engine version\n"
                  << "  .status     Show world status\n";
        return AppState::RUNNING;
    }

    if (command == ".version")
    {
        std::cout << "Chronicle v0.1 — Ironhold World Engine\n";
        return AppState::RUNNING;
    }

    if (command == ".status")
    {
        if (world.isPersistent())
        {
            std::cout << "World: online — " << world.getFilename()
                      << " (" << world.getPlayerCount() << " entities, "
                      << world.getPageCount() << " pages)\n";
        }
        else
        {
            std::cout << "World: offline\n";
        }
        return AppState::RUNNING;
    }

    std::cout << "Unknown command. Type '.help' for a list of valid commands.\n";
    return AppState::UNKNOWN;
}

int main(int argc, char* argv[])
{
    std::string db_file = "";
    if (argc > 1)
    {
        db_file = argv[1];
    }

    WorldState world(db_file); // Instantiate with file argument
    InputBuffer buffer; 
    std::string line;

    while (true)
    {
        std::cout << "ironhold> " << std::flush;

        if (!std::getline(std::cin, line))
        {
            world.flush();
            break;
        }

        buffer.set_input(line);
        if (buffer.is_empty())
        {
            continue;
        }

        std::string_view cmd = buffer.get_command();

        if (!cmd.empty() && cmd.front() == '.')
        {
            AppState state = handle_system_command(cmd, world);
            if (state == AppState::QUIT)
            {
                break;
            }
        }
        else
        {
            // Handle WORLD command
            Command parsedCmd;
            ParseResult parseResult = chronicle::parseWorldCommand(std::string(cmd), parsedCmd);
            if (parseResult == ParseResult::SUCCESS)
            {
                ExecResult execResult = chronicle::executeWorldCommand(parsedCmd, world);
                if (execResult == ExecResult::FAILURE)
                {
                    // Error output is handled within executeWorldCommand
                }
            }
            else
            {
                std::cout << "Error: Invalid command syntax.\n";
                std::cout << "Usage: SPAWN PLAYER <id> <username> <email>\n";
                std::cout << "       LIST PLAYERS\n";
            }
        }
    }

    return 0;
}