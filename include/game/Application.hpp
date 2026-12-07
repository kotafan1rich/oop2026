#pragma once

#include <memory>
#include <string>

#include "game/menu/MainMenu.hpp"
#include "game/logging/Logger.hpp"
#include "game/save/LoadedGame.hpp"

const std::string invalidGameModeText = "Unknown game mode";
const std::string menuErrorText = "Ошибка: ";
constexpr int initialWorldHeight = 30;
constexpr int initialWorldWidth = 30;
constexpr int randomLevelCount = 3;
constexpr int fileLevelCount = 2;

class Application {
   private:
    Logger<> logger_;

    template <class Generator, int Count>
    std::unique_ptr<LoadedGame> runGame(std::unique_ptr<LoadedGame> loaded);
    std::unique_ptr<LoadedGame> runMode(const std::string& mode,
                                        std::unique_ptr<LoadedGame> loaded);

   public:
    void run();
};
