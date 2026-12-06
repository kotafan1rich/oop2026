#pragma once

#include <string>

#include "game/levels/LevelGeneratorState.hpp"
#include "terminal/Terminal.hpp"

const std::string loadModeName = "load";
const std::string exitModeName = "exit";
const std::string mainMenuText =
    "Главное меню\n\n1. Новая игра\n2. Загрузить сохранение\nq. Выход\n";
const std::string modeMenuText =
    "Режим игры\n\n1. Заданный уровень\n2. Случайные уровни\n"
    "3. Бесконечная игра\n4. Уровни из файла\nq. Назад\n";

class MainMenu {
   private:
    Terminal terminal_;
    std::string chooseMode();

   public:
    std::string choose(const std::string& message);
};
