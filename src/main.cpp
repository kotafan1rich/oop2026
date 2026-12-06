#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "game/Application.hpp"

int main(int argc, char* argv[]) {
    try {
        if (argc > 2) throw std::invalid_argument(gameUsageText);
        std::string mode;
        if (argc == 2) mode = argv[1];
        if (!mode.empty() && mode != presetModeName && mode != randomModeName &&
            mode != endlessModeName && mode != fileModeName && mode != loadModeName) {
            throw std::invalid_argument(gameUsageText);
        }
        Application application;
        application.run(mode);
        return 0;
    } catch (const std::exception& error) {
        std::cout << "Fatal error: " << error.what() << '\n';
        return 1;
    }
}
