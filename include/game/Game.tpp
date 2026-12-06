#include "game/abilities/Heal.hpp"
#include "game/abilities/RangedAttack.hpp"
#include "game/abilities/Splash.hpp"
#include "game/abilities/Teleport.hpp"
#include "game/units/Player.hpp"
#include "game/world/World.hpp"
#include "terminal/Renderer.hpp"
#include <algorithm>

template <class LevelGenerator, int LevelCount>
Game<LevelGenerator, LevelCount>::Game(int height, int width)
    : input_(terminal_),
      height_(std::clamp(height, minHeight, maxHeight)),
      width_(std::clamp(width, minWidth, maxWidth)),
      abilityMenu_(terminal_, input_) {
    if (LevelCount < 0) throw std::invalid_argument(invalidLevelCountText);
    createLevel();
}

template <class LevelGenerator, int LevelCount>
Game<LevelGenerator, LevelCount>::~Game() {}

template <class LevelGenerator, int LevelCount>
Game<LevelGenerator, LevelCount>::Game(LoadedGame loaded)
    : input_(terminal_), height_(loaded.info.height), width_(loaded.info.width),
      currentLevel_(loaded.info.levelNumber), totalLevels_(loaded.info.levelCount),
      loaded_(true), world_(std::move(loaded.world)), abilityMenu_(terminal_, input_) {
    if (!world_) throw std::invalid_argument(loadModeErrorText);
    std::string mode = loaded.info.generator.mode;
    if (mode == endlessModeName) mode = randomModeName;
    if (mode != levelGenerator_.getState().mode) {
        throw std::invalid_argument(loadModeErrorText);
    }
    levelGenerator_.restoreState(loaded.info.generator);
    backlitingMode_ = static_cast<BacklightMode>(loaded.info.backlightMode);
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::createLevel() {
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
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::isLastLevel() const {
    return totalLevels_ > 0 && currentLevel_ >= totalLevels_;
}

template <class LevelGenerator, int LevelCount>
WorldView Game<LevelGenerator, LevelCount>::buildView() const {
    WorldView view = viewBuilder_.build(*world_);
    view.levelNumber = currentLevel_;
    view.levelCount = totalLevels_;
    return view;
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::loadControls() {
    if (!input_.loadBindings(controlsConfigPath)) {
        terminal_.draw(controlsLoadErrorText);
        terminal_.readChar();
    }
    renderer_.setControlsHint(input_.getControlsHint());
}

template <class LevelGenerator, int LevelCount>
SaveInfo Game<LevelGenerator, LevelCount>::getSaveInfo() const {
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

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::saveGame() {
    try {
        SaveWriter writer;
        writer.save(saveFilePath, *world_, getSaveInfo());
        renderer_.setMessage(saveSuccessText);
    } catch (const std::exception&) {
        renderer_.setMessage(saveFailureText);
    }
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::loadGame() {
    try {
        SaveReader reader;
        pendingLoad_ = reader.load();
        return true;
    } catch (const std::exception&) {
        renderer_.setMessage(loadFailureText);
        return false;
    }
}

template <class LevelGenerator, int LevelCount>
std::string Game<LevelGenerator, LevelCount>::renderWorld() {
    world_->markSeen();
    WorldView view = buildView();
    renderer_.drawWorld(view, backlitingMode_);
    return renderer_.renderWorld(view, backlitingMode_);
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::showLevelResult(LevelResult result) {
    if (result == LevelResult::Completed) {
        renderer_.setMessage(gameCompletedText);
    } else if (result == LevelResult::Defeat) {
        renderer_.setMessage(playerDefeatedText);
    }
    terminal_.draw(renderWorld());
    terminal_.readChar();
}

template <class LevelGenerator, int LevelCount>
std::unique_ptr<LoadedGame> Game<LevelGenerator, LevelCount>::Run() {
    loadControls();
    if (loaded_) renderer_.setMessage(loadSuccessText);
    else if (!chooseAbility()) return nullptr;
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

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::playLevel() {
    LevelResult result = world_->getLevelResult();
    while (result == LevelResult::InProgress) {
        terminal_.draw(renderWorld());
        Command command = input_.getCommand();
        renderer_.setMessage({});
        if (command == Command::Quit) return false;

        bool turnEnded = processCommand(command);
        if (pendingLoad_) return false;
        result = world_->getLevelResult();
        if (result == LevelResult::InProgress && turnEnded) {
            world_->moveBots();
            result = world_->endTurn();
        }
    }
    return true;
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::processCommand(const Command& command) {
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
    if (!pendingLoad_) handleGameEvents();
    return processed;
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::movePlayer(Command command) {
    switch (command) {
        case Command::Up:
            return world_->movePlayer(0, -1);
        case Command::Right:
            return world_->movePlayer(1, 0);
        case Command::Down:
            return world_->movePlayer(0, 1);
        case Command::Left:
            return world_->movePlayer(-1, 0);
        default:
            return false;
    }
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::useAbility() {
    std::optional<AbilityType> choice =
        abilityMenu_.choose(world_->getPlayer().getAllAbilityTypes());
    if (!choice) return false;
    AbilityType abilityType = *choice;

    switch (abilityType) {
        case AbilityType::Heal:
        case AbilityType::Splash:
            return world_->useAbility(world_->getPlayer(), abilityType,
                                     std::nullopt);

        case AbilityType::RangedAttack:
        case AbilityType::Teleport: {
            auto ability = world_->getPlayer().getAbility(abilityType);
            if (!ability) {
                break;
            }
            std::optional<Point> target =
                choosePointInRadius(ability->get().range());
            if (pendingLoad_) return false;
            return world_->useAbility(world_->getPlayer(), abilityType, target);
        }
        default:
            break;
    }
    return false;
}

template <class LevelGenerator, int LevelCount>
std::optional<Point> Game<LevelGenerator, LevelCount>::choosePointInRadius(int radius) {
    Point point = world_->getPlayer().getPosition();
    Point center = point;
    WorldView view = buildView();
    drawTargetSelection(view, center, point, radius);

    while (true) {
        Command command = input_.getCommand();
        renderer_.setMessage({});
        if (command == Command::Enter) return point;
        if (command == Command::Quit) return std::nullopt;

        if (command == Command::Save) {
            saveGame();
            drawTargetSelection(view, center, point, radius);
        } else if (command == Command::Load) {
            if (loadGame()) return std::nullopt;
            drawTargetSelection(view, center, point, radius);
        } else if (command == Command::NextBacklightingMode) {
            nextBacklightingMode();
            drawTargetSelection(view, center, point, radius);
        } else if (moveTarget(point, center, radius, command)) {
            drawTargetSelection(view, center, point, radius);
        }
    }
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::drawTargetSelection(const WorldView& view, const Point& center,
                                const Point& point, int radius) {
    renderer_.drawWorld(view, backlitingMode_);
    renderer_.highlightCircle(view, center.getX(), center.getY(), radius + 1);
    renderer_.highlightPoint(view, point.getX(), point.getY());
    terminal_.draw(renderer_.renderWorld(view, backlitingMode_));
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::moveTarget(Point& point, const Point& center, int radius,
                       Command command) {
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
    if (!world_->isInside(next) || center.dist(next) > radius) return false;
    point = next;
    return true;
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::nextBacklightingMode() {
    int next = (static_cast<int>(backlitingMode_) + 1) %
               static_cast<int>(BacklightMode::Count_);

    backlitingMode_ = static_cast<BacklightMode>(next);
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::handleGameEvents() {
    std::optional<GameEvent> event = world_->popEvent();
    while (event) {
        switch (event->eventType) {
            case EvnetType::LevelUp:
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

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::chooseAbility() {
    Player& player = world_->getPlayer();
    std::optional<AbilityType> choice = abilityMenu_.choose();
    if (!choice) return false;
    AbilityType abilityType = *choice;

    auto ability = player.getAbility(abilityType);
    if (ability) {
        player.upgradeAbility(abilityType);
    } else {
        addAbility(abilityType);
    }
    return true;
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::addAbility(AbilityType abilityType) {
    world_->getPlayer().addAbility(createAbility(abilityType));
}

template <class LevelGenerator, int LevelCount>
std::unique_ptr<Ability> Game<LevelGenerator, LevelCount>::createAbility(AbilityType abilityType) const {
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
