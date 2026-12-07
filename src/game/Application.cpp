#include "game/Application.hpp"

#include <stdexcept>

#include "game/Game.hpp"
#include "game/levels/FileLevelGenerator.hpp"
#include "game/levels/PresetLevelGenerator.hpp"
#include "game/levels/RandomLevelGenerator.hpp"
#include "game/save/SaveReader.hpp"
#include "terminal/FileRenderer.hpp"

template <class Generator, int Count>
std::unique_ptr<LoadedGame> Application::runGame(
    std::unique_ptr<LoadedGame> loaded) {
    if (loaded) {
        Game<Generator, Count, FileRenderer> game(std::move(*loaded), logger_);
        return game.Run();
    }

    Game<Generator, Count, FileRenderer> game(initialWorldHeight,
                                              initialWorldWidth, logger_);
    return game.Run();
}

std::unique_ptr<LoadedGame> Application::runMode(
    const std::string& mode, std::unique_ptr<LoadedGame> loaded) {
    if (mode == presetModeName) {
        return runGame<PresetLevelGenerator, 1>(std::move(loaded));
    }

    if (mode == randomModeName) {
        return runGame<RandomLevelGenerator, randomLevelCount>(
            std::move(loaded));
    }

    if (mode == endlessModeName) {
        return runGame<RandomLevelGenerator, 0>(std::move(loaded));
    }

    if (mode == fileModeName) {
        return runGame<FileLevelGenerator, fileLevelCount>(std::move(loaded));
    }

    throw std::invalid_argument(invalidGameModeText);
}

void Application::run() {
    std::string mode;
    std::string message;

    if (!logger_.loadSettings()) {
        message = logConfigErrorText + "\n\n";
    }

    logger_.write(LogLevel::ProgramInfo, programStartedLog);

    std::unique_ptr<LoadedGame> loaded;

    while (true) {
        if (mode.empty()) {
            logger_.write(LogLevel::ProgramInfo, mainMenuLog);
            MainMenu menu;
            mode = menu.choose(message);
        }

        if (mode == exitModeName) {
            logger_.write(LogLevel::ProgramInfo, programExitedLog);
            return;
        }

        message.clear();

        try {
            if (mode == loadModeName) {
                logger_.write(LogLevel::ProgramInfo, loadAttemptLog);
                SaveReader reader;
                loaded = reader.load();
                mode = loaded->info.generator.mode;
            } else if (!loaded) {
                logger_.write(LogLevel::ProgramInfo, newGameLog + mode);
            }

            loaded = runMode(mode, std::move(loaded));
            mode = loaded ? loaded->info.generator.mode : std::string();
        } catch (const std::exception& error) {
            logger_.write(LogLevel::ProgramError,
                          programFailureLog + error.what());
            message = menuErrorText + error.what() + "\n\n";
            loaded.reset();
            mode.clear();
        }
    }
}
