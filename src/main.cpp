#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "game/Game.hpp"
#include "game/levels/FileLevelGenerator.hpp"
#include "game/levels/PresetLevelGenerator.hpp"
#include "game/levels/RandomLevelGenerator.hpp"

void runMode(const std::string& mode) {
    if (mode == presetModeName) {
        Game<PresetLevelGenerator, 1> game(initialWorldHeight, initialWorldWidth);
        game.Run();
    } else if (mode == randomModeName) {
        Game<RandomLevelGenerator, randomLevelCount> game(initialWorldHeight,
                                                         initialWorldWidth);
        game.Run();
    } else if (mode == endlessModeName) {
        Game<RandomLevelGenerator, 0> game(initialWorldHeight, initialWorldWidth);
        game.Run();
    } else if (mode == fileModeName) {
        Game<FileLevelGenerator, fileLevelCount> game(initialWorldHeight,
                                                     initialWorldWidth);
        game.Run();
    } else {
        throw std::invalid_argument(gameUsageText);
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 2) throw std::invalid_argument(gameUsageText);
        std::string mode = presetModeName;
        if (argc == 2) mode = argv[1];
        runMode(mode);
        return 0;
    } catch (const std::exception& error) {
        std::cout << "Fatal error: " << error.what() << '\n';
        return 1;
    }
}
