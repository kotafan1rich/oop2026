#pragma once

#include <optional>
#include <memory>
#include <stdexcept>
#include <string>

#include "game/menu/AbilityMenu.hpp"
#include "game/logging/Logger.hpp"
#include "game/save/SaveWriter.hpp"
#include "game/save/SaveReader.hpp"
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
const std::string playerDefeatedText = "Поражение. Любая клавиша: меню";
const std::string gameCompletedText = "Победа. Любая клавиша: меню";
const std::string invalidLevelCountText = "Level count cannot be negative";
const std::string saveSuccessText = "Сохранено";
const std::string saveFailureText = "Ошибка сохранения";
const std::string loadSuccessText = "Загружено";
const std::string loadFailureText = "Ошибка загрузки";

template <class LevelGenerator, int LevelCount, class Visualization = Renderer>
class Game {
   private:
    Logger<>& logger_;
    Terminal terminal_;
    Visualization renderer_;
    Input input_;
    int height_;
    int width_;
    int currentLevel_ = 1;
    int totalLevels_ = LevelCount;
    bool loaded_ = false;
    std::unique_ptr<LoadedGame> pendingLoad_;
    std::unique_ptr<World> world_;
    LevelGenerator levelGenerator_;
    WorldViewBuilder viewBuilder_;

    AbilityMenu abilityMenu_;
    BacklightMode backlitingMode_ = BacklightMode::Default;

    void loadControls();
    SaveInfo getSaveInfo() const;
    void saveGame();
    bool loadGame();
    void createLevel();
    bool playLevel();
    bool movePlayer(Command command);
    bool tryMovePlayer(int dx, int dy);
    bool applyAbility(AbilityType type, std::optional<Point> target);
    bool isLastLevel() const;
    WorldView buildView() const;
    std::string renderWorld();
    void showLevelResult(LevelResult result);
    void drawTargetSelection(const WorldView& view, const Point& center,
                             const Point& point, int radius);
    bool moveTarget(Point& point, const Point& center, int radius,
                    Command command);

   public:
    Game(int height, int width, Logger<>& logger);
    Game(LoadedGame loaded, Logger<>& logger);
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    std::unique_ptr<LoadedGame> Run();
    bool processCommand(const Command& command);

    bool useAbility();
    bool chooseAbility();
    void addAbility(AbilityType abilityType);
    std::unique_ptr<Ability> createAbility(AbilityType abilityType) const;

    std::optional<Point> choosePointInRadius(int radius);

    void nextBacklightingMode();

    void handleGameEvents();
};

#include "game/Game.tpp"
