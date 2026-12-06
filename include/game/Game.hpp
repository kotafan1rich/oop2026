#pragma once

#include <optional>
#include <string>

#include "game/menu/AbilityMenu.hpp"
#include "game/levels/PresetLevelGenerator.hpp"
#include "game/view/WorldViewBuilder.hpp"
#include "game/world/World.hpp"
#include "terminal/Input.hpp"
#include "terminal/Renderer.hpp"
#include "terminal/Terminal.hpp"

const std::string controlsConfigPath = "config/controls.txt";
const std::string controlsLoadErrorText =
    "Не удалось загрузить " + controlsConfigPath +
    ": файл отсутствует или содержит ошибки.\n"
    "Используется стандартное управление.\n"
    "Нажмите любую клавишу, чтобы продолжить.\n";
const std::string levelCompletedText = "\nУровень пройден!\n";
const std::string playerDefeatedText = "\nИгрок погиб.\n";

class Game {
   private:
    Terminal terminal_;
    Renderer renderer_;
    Input input_;
    World world_;
    WorldViewBuilder viewBuilder_;

    AbilityMenu abilityMenu_;
    BacklightMode backlitingMode_ = BacklightMode::Default;

    void loadControls();
    std::string renderWorld();
    void showLevelResult(LevelResult result);
    void drawTargetSelection(const WorldView& view, const Point& center,
                             const Point& point, int radius);
    bool moveTarget(Point& point, const Point& center, int radius,
                    Command command);

   public:
    Game(int height, int width);
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void Run();
    bool processCommand(const Command& command);

    bool useAbility();
    void chooseAbility();
    void addAbility(AbilityType abilityType);
    std::unique_ptr<Ability> createAbility(AbilityType abilityType) const;

    std::optional<Point> choosePointInRadius(int radius);

    void nextBacklightingMode();

    void handleGameEvents();
};
