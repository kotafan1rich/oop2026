#pragma once

#include <memory>
#include <string>

#include "game/menu/MainMenu.hpp"
#include "game/save/LoadedGame.hpp"

const std::string gameUsageText = "Usage: ./build/game [preset|random|endless|file|load]";
const std::string menuErrorText = "Ошибка: ";
constexpr int initialWorldHeight = 30;
constexpr int initialWorldWidth = 30;
constexpr int randomLevelCount = 3;
constexpr int fileLevelCount = 2;

class Application {
   private:
    template <class Generator, int Count>
    std::unique_ptr<LoadedGame> runGame(std::unique_ptr<LoadedGame> loaded);
    std::unique_ptr<LoadedGame> runMode(const std::string& mode,
                                       std::unique_ptr<LoadedGame> loaded);

   public:
    void run(const std::string& initialMode);
};
