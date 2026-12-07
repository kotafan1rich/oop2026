#include <algorithm>

#include "game/abilities/Heal.hpp"
#include "game/abilities/RangedAttack.hpp"
#include "game/abilities/Splash.hpp"
#include "game/abilities/Teleport.hpp"
#include "game/units/Player.hpp"
#include "game/world/World.hpp"
#include "terminal/Renderer.hpp"

template <class LevelGenerator, int LevelCount, class Visualization>
Game<LevelGenerator, LevelCount, Visualization>::Game(int height, int width,
                                                      Logger<>& logger)
    : logger_(logger),
      input_(terminal_),
      height_(std::clamp(height, minHeight, maxHeight)),
      width_(std::clamp(width, minWidth, maxWidth)),
      abilityMenu_(terminal_, input_) {
    if (LevelCount < 0) {
        throw std::invalid_argument(invalidLevelCountText);
    }

    createLevel();
}

template <class LevelGenerator, int LevelCount, class Visualization>
Game<LevelGenerator, LevelCount, Visualization>::~Game() {
}

template <class LevelGenerator, int LevelCount, class Visualization>
Game<LevelGenerator, LevelCount, Visualization>::Game(LoadedGame loaded,
                                                      Logger<>& logger)
    : logger_(logger),
      input_(terminal_),
      height_(loaded.info.height),
      width_(loaded.info.width),
      currentLevel_(loaded.info.levelNumber),
      totalLevels_(loaded.info.levelCount),
      loaded_(true),
      world_(std::move(loaded.world)),
      abilityMenu_(terminal_, input_) {
    if (!world_) {
        throw std::invalid_argument(loadModeErrorText);
    }

    std::string mode = loaded.info.generator.mode;
    if (mode == endlessModeName) {
        mode = randomModeName;
    }

    if (mode != levelGenerator_.getState().mode) {
        throw std::invalid_argument(loadModeErrorText);
    }

    levelGenerator_.restoreState(loaded.info.generator);
    backlitingMode_ = static_cast<BacklightMode>(loaded.info.backlightMode);
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::createLevel() {
    auto nextWorld = std::make_unique<World>(height_, width_);
    Point start = levelGenerator_.generate(*nextWorld, currentLevel_);
    std::unique_ptr<Player> player;

    if (world_) {
        player = world_->takePlayer();
        player->prepareForLevel();
    } else {
        player = std::make_unique<Player>();
        player->setAttack(initialPlayerAttack);
    }

    player->setPosition(start);
    nextWorld->addPlayer(std::move(player));
    world_ = std::move(nextWorld);
    logger_.write(LogLevel::GameInfo,
                  levelCreatedLog + std::to_string(currentLevel_));
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::isLastLevel() const {
    return totalLevels_ > 0 && currentLevel_ >= totalLevels_;
}

template <class LevelGenerator, int LevelCount, class Visualization>
WorldView Game<LevelGenerator, LevelCount, Visualization>::buildView() const {
    WorldView view = viewBuilder_.build(*world_);
    view.levelNumber = currentLevel_;
    view.levelCount = totalLevels_;
    return view;
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::loadControls() {
    if (!input_.loadBindings(controlsConfigPath)) {
        logger_.write(LogLevel::ProgramError, controlsFailureLog);
        terminal_.draw(controlsLoadErrorText);
        terminal_.readChar();
    }

    renderer_.setControlsHint(input_.getControlsHint());
}

template <class LevelGenerator, int LevelCount, class Visualization>
SaveInfo Game<LevelGenerator, LevelCount, Visualization>::getSaveInfo() const {
    SaveInfo info;
    info.levelNumber = currentLevel_;
    info.levelCount = totalLevels_;
    info.height = height_;
    info.width = width_;
    info.backlightMode = static_cast<int>(backlitingMode_);
    info.generator = levelGenerator_.getState();
    if (totalLevels_ == 0 && info.generator.mode == randomModeName) {
        info.generator.mode = endlessModeName;
    }

    return info;
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::saveGame() {
    try {
        SaveWriter writer;
        writer.save(saveFilePath, *world_, getSaveInfo());
        renderer_.setMessage(saveSuccessText);
        logger_.write(LogLevel::ProgramInfo, saveSuccessLog);
    } catch (const std::exception& error) {
        logger_.write(LogLevel::ProgramError, saveFailureLog + error.what());
        renderer_.setMessage(saveFailureText);
    }
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::loadGame() {
    try {
        logger_.write(LogLevel::ProgramInfo, loadAttemptLog);
        SaveReader reader;
        pendingLoad_ = reader.load();
        return true;
    } catch (const std::exception& error) {
        logger_.write(LogLevel::ProgramError, loadFailureLog + error.what());
        renderer_.setMessage(loadFailureText);
        return false;
    }
}

template <class LevelGenerator, int LevelCount, class Visualization>
std::string Game<LevelGenerator, LevelCount, Visualization>::renderWorld() {
    world_->markSeen();
    WorldView view = buildView();
    renderer_.drawWorld(view, backlitingMode_);
    return renderer_.renderWorld(view, backlitingMode_);
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::showLevelResult(
    LevelResult result) {
    if (result == LevelResult::Completed) {
        renderer_.setMessage(gameCompletedText);
        logger_.write(LogLevel::GameInfo, gameWonLog);
    } else if (result == LevelResult::Defeat) {
        renderer_.setMessage(playerDefeatedText);
        logger_.write(LogLevel::GameInfo, gameLostLog);
    }

    terminal_.draw(renderWorld());
    terminal_.readChar();
}

template <class LevelGenerator, int LevelCount, class Visualization>
std::unique_ptr<LoadedGame>
Game<LevelGenerator, LevelCount, Visualization>::Run() {
    loadControls();

    bool visualizationLoaded = renderer_.loadSettings();
    if (!visualizationLoaded) {
        renderer_.setMessage(visualizationLoadErrorText);
        logger_.write(LogLevel::ProgramError, visualizationFailureLog);
    }

    if (loaded_) {
        logger_.write(LogLevel::ProgramInfo, loadSuccessLog);
    }

    if (loaded_ && visualizationLoaded) {
        renderer_.setMessage(loadSuccessText);
    }

    if (!loaded_ && !chooseAbility()) {
        return nullptr;
    }

    while (playLevel()) {
        LevelResult result = world_->getLevelResult();
        if (result == LevelResult::Defeat || isLastLevel()) {
            showLevelResult(result);
            return nullptr;
        }

        currentLevel_++;
        createLevel();
    }

    return std::move(pendingLoad_);
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::playLevel() {
    LevelResult result = world_->getLevelResult();
    while (result == LevelResult::InProgress) {
        terminal_.draw(renderWorld());
        Command command = input_.getCommand();
        renderer_.setMessage({});
        if (command == Command::Quit) {
            return false;
        }

        bool turnEnded = processCommand(command);
        if (pendingLoad_) {
            return false;
        }

        result = world_->getLevelResult();
        if (result == LevelResult::InProgress && turnEnded) {
            world_->moveBots();
            result = world_->endTurn();
            logger_.write(LogLevel::GameInfo, turnFinishedLog);
        }
    }

    return true;
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::processCommand(
    const Command& command) {
    if (command == Command::Save) {
        saveGame();
        return false;
    }

    if (command == Command::Load) {
        loadGame();
        return false;
    }

    bool processed = movePlayer(command);

    switch (command) {
        case Command::Wait:
            processed = true;
            break;

        case Command::Use:
            useAbility();
            processed = false;
            break;

        case Command::NextBacklightingMode:
            nextBacklightingMode();
            processed = false;
            break;

        case Command::UseHealthItem:
            world_->getPlayer().useItem(ItemType::Health);
            break;
        case Command::UseEnergyItem:
            world_->getPlayer().useItem(ItemType::Energy);
            break;
        case Command::UseAttackItem:
            world_->getPlayer().useItem(ItemType::Attack);
            break;
        default:
            break;
    }

    if (!pendingLoad_) {
        handleGameEvents();
    }

    return processed;
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::movePlayer(
    Command command) {
    switch (command) {
        case Command::Up:
            return tryMovePlayer(0, -1);
        case Command::Right:
            return tryMovePlayer(1, 0);
        case Command::Down:
            return tryMovePlayer(0, 1);
        case Command::Left:
            return tryMovePlayer(-1, 0);
        default:
            return false;
    }
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::useAbility() {
    std::optional<AbilityType> choice =
        abilityMenu_.choose(world_->getPlayer().getAllAbilityTypes());
    if (!choice) {
        return false;
    }

    AbilityType abilityType = *choice;

    switch (abilityType) {
        case AbilityType::Heal:
        case AbilityType::Splash:
            return applyAbility(abilityType, std::nullopt);

        case AbilityType::RangedAttack:
        case AbilityType::Teleport: {
            auto ability = world_->getPlayer().getAbility(abilityType);
            if (!ability) {
                break;
            }

            std::optional<Point> target =
                choosePointInRadius(ability->get().range());
            if (pendingLoad_) {
                return false;
            }

            return applyAbility(abilityType, target);
        }
        default:
            break;
    }

    return false;
}

template <class LevelGenerator, int LevelCount, class Visualization>
std::optional<Point> Game<LevelGenerator, LevelCount,
                          Visualization>::choosePointInRadius(int radius) {
    Point point = world_->getPlayer().getPosition();
    Point center = point;
    WorldView view = buildView();
    drawTargetSelection(view, center, point, radius);

    while (true) {
        Command command = input_.getCommand();
        renderer_.setMessage({});
        if (command == Command::Enter) {
            return point;
        }

        if (command == Command::Quit) {
            return std::nullopt;
        }

        if (command == Command::Save) {
            saveGame();
            drawTargetSelection(view, center, point, radius);
        } else if (command == Command::Load) {
            if (loadGame()) {
                return std::nullopt;
            }

            drawTargetSelection(view, center, point, radius);
        } else if (command == Command::NextBacklightingMode) {
            nextBacklightingMode();
            drawTargetSelection(view, center, point, radius);
        } else if (moveTarget(point, center, radius, command)) {
            drawTargetSelection(view, center, point, radius);
        }
    }
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::drawTargetSelection(
    const WorldView& view, const Point& center, const Point& point,
    int radius) {
    renderer_.drawWorld(view, backlitingMode_);
    renderer_.highlightCircle(view, center.getX(), center.getY(), radius + 1);
    renderer_.highlightPoint(view, point.getX(), point.getY());
    terminal_.draw(renderer_.renderWorld(view, backlitingMode_));
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::moveTarget(
    Point& point, const Point& center, int radius, Command command) {
    int x = point.getX();
    int y = point.getY();
    switch (command) {
        case Command::Down:
            y++;
            break;
        case Command::Left:
            x--;
            break;
        case Command::Up:
            y--;
            break;
        case Command::Right:
            x++;
            break;
        default:
            return false;
    }

    Point next(x, y);
    if (!world_->isInside(next) || center.dist(next) > radius) {
        logger_.write(
            LogLevel::GameError,
            targetFailureLog + std::to_string(x) + "," + std::to_string(y));
        return false;
    }

    point = next;
    return true;
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::nextBacklightingMode() {
    int next = (static_cast<int>(backlitingMode_) + 1) %
               static_cast<int>(BacklightMode::Count_);

    backlitingMode_ = static_cast<BacklightMode>(next);
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::handleGameEvents() {
    std::optional<GameEvent> event = world_->popEvent();
    while (event) {
        switch (event->eventType) {
            case EvnetType::LevelUp:
                logger_.write(
                    LogLevel::GameInfo,
                    rankIncreasedLog +
                        std::to_string(world_->getPlayer().getLevel()));
                if (!chooseAbility()) {
                    world_->pushEvent(*event);
                    return;
                }

                break;

            default:
                break;
        }

        event = world_->popEvent();
    }
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::chooseAbility() {
    Player& player = world_->getPlayer();
    std::optional<AbilityType> choice = abilityMenu_.choose();
    if (!choice) {
        return false;
    }

    AbilityType abilityType = *choice;

    auto ability = player.getAbility(abilityType);
    if (ability) {
        player.upgradeAbility(abilityType);
        logger_.write(
            LogLevel::GameInfo,
            abilityUpgradedLog + std::to_string(static_cast<int>(abilityType)));
    } else {
        addAbility(abilityType);
        logger_.write(
            LogLevel::GameInfo,
            abilityAddedLog + std::to_string(static_cast<int>(abilityType)));
    }

    return true;
}

template <class LevelGenerator, int LevelCount, class Visualization>
void Game<LevelGenerator, LevelCount, Visualization>::addAbility(
    AbilityType abilityType) {
    world_->getPlayer().addAbility(createAbility(abilityType));
}

template <class LevelGenerator, int LevelCount, class Visualization>
std::unique_ptr<Ability>
Game<LevelGenerator, LevelCount, Visualization>::createAbility(
    AbilityType abilityType) const {
    switch (abilityType) {
        case AbilityType::Heal:
            return std::make_unique<Heal>();
        case AbilityType::Splash:
            return std::make_unique<Splash>();
        case AbilityType::RangedAttack: {
            auto ability = std::make_unique<RangedAttack>();
            ability->addAppliedStatus(rangedBurningDefault);
            return ability;
        }
        case AbilityType::Teleport:
            return std::make_unique<Teleport>();
    }

    throw std::invalid_argument("Unknown ability type");
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::tryMovePlayer(int dx,
                                                                    int dy) {
    Point from = world_->getPlayer().getPosition();
    bool moved = world_->movePlayer(dx, dy);
    if (moved) {
        Point to = world_->getPlayer().getPosition();
        logger_.write(LogLevel::GameInfo,
                      movementLog + std::to_string(from.getX()) + "," +
                          std::to_string(from.getY()) + " -> " +
                          std::to_string(to.getX()) + "," +
                          std::to_string(to.getY()));
    } else {
        logger_.write(LogLevel::GameError,
                      movementFailureLog + std::to_string(from.getX() + dx) +
                          "," + std::to_string(from.getY() + dy));
    }

    return moved;
}

template <class LevelGenerator, int LevelCount, class Visualization>
bool Game<LevelGenerator, LevelCount, Visualization>::applyAbility(
    AbilityType type, std::optional<Point> target) {
    bool used = world_->useAbility(world_->getPlayer(), type, target);
    if (!target &&
        (type == AbilityType::RangedAttack || type == AbilityType::Teleport)) {
        return used;
    }

    std::string ability = std::to_string(static_cast<int>(type));
    if (used) {
        logger_.write(LogLevel::GameInfo, abilityUsedLog + ability);
    } else {
        logger_.write(LogLevel::GameError, abilityFailureLog + ability);
    }

    return used;
}
