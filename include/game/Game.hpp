#pragma once

#include <optional>
#include <memory>
#include <stdexcept>
#include <string>

#include "game/menu/AbilityMenu.hpp"
#include "game/save/SaveWriter.hpp"
#include "game/view/WorldViewBuilder.hpp"
#include "game/world/World.hpp"
#include "terminal/Input.hpp"
#include "terminal/Renderer.hpp"
#include "terminal/Terminal.hpp"

const std::string controlsConfigPath = "config/controls.json";
const std::string controlsLoadErrorText =
    "Не удалось загрузить " + controlsConfigPath +
    ": файл отсутствует или содержит ошибки.\n"
    "Используется стандартное управление.\n"
    "Нажмите любую клавишу, чтобы продолжить.\n";
const std::string playerDefeatedText = "\nИгрок погиб.\n";
const std::string gameCompletedText = "\nВсе уровни пройдены!\n";
const std::string invalidLevelCountText = "Level count cannot be negative";
const std::string saveSuccessText = "Сохранено";
const std::string saveFailureText = "Ошибка сохранения";
const std::string gameUsageText = "Usage: ./build/game [preset|random|endless|file]";
constexpr int initialWorldHeight = 30;
constexpr int initialWorldWidth = 30;
constexpr int randomLevelCount = 3;
constexpr int fileLevelCount = 2;

template <class LevelGenerator, int LevelCount>
class Game {
   private:
    Terminal terminal_;
    Renderer renderer_;
    Input input_;
    int height_;
    int width_;
    int currentLevel_ = 1;
    std::unique_ptr<World> world_;
    LevelGenerator levelGenerator_;
    WorldViewBuilder viewBuilder_;

    AbilityMenu abilityMenu_;
    BacklightMode backlitingMode_ = BacklightMode::Default;

    void loadControls();
    SaveInfo getSaveInfo() const;
    void saveGame();
    void createLevel();
    bool playLevel();
    bool movePlayer(Command command);
    bool isLastLevel() const;
    WorldView buildView() const;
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

#include "game/Game.tpp"
