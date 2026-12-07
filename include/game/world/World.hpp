#pragma once

#include <functional>
#include <optional>
#include <queue>
#include <string>
#include <vector>

#include "game/levels/LevelResult.hpp"
#include "game/navigation/PathFinder.hpp"
#include "game/units/Player.hpp"
#include "game/units/Robot.hpp"
#include "game/world/Cell.hpp"
#include "game/world/Factory.hpp"

constexpr int maxHeight = 100;
constexpr int maxWidth = 100;
constexpr int minHeight = 5;
constexpr int minWidth = 5;
const std::string occupiedWorldResizeText =
    "Cannot resize a world with game objects";

enum class MoveResult {
    Blocked,
    Moved,
    Interacted,
};

enum class EvnetType {
    LevelUp,
    Damage,
    Heal,
};

struct GameEvent {
    EvnetType eventType;
    std::optional<Point> point;
};

class World {
   private:
    std::mt19937 generator_;

    int height_;
    int width_;

    std::queue<GameEvent> events_;

    std::vector<std::vector<Cell>> field_;
    std::vector<std::unique_ptr<Robot>> robots_;
    std::vector<std::unique_ptr<Factory>> factories_;
    std::unique_ptr<Player> player_;

    PathFinder pathFinder_;

    void updateRobots();
    void removeDeadRobots();
    void updateFactories();

    bool moveRobotUsingSpeed(
        Robot& robot,
        const std::function<Point(const Robot&)>& selectNextPoint);

   public:
    World(int height, int width);
    ~World();
    void resize(int height, int width);

    int getWidth() const;
    int getHeight() const;

    const Cell& getCell(const Point& point) const;
    Cell& getCell(const Point& point);

    bool useAbility(Robot& owner, AbilityType ability,
                    std::optional<Point> target);
    void addStatuses(Robot& target, Cell& cell);

    std::optional<GameEvent> popEvent();
    void pushEvent(GameEvent event);
    std::queue<GameEvent> getEvents() const;
    std::string getRandomState() const;
    void setRandomState(const std::string& state);

    void addRobot(std::unique_ptr<Robot> robot);
    bool attackRobots(Robot& owner, Robot& target);
    bool attackRobots(Robot& owner, Robot& target, int damage);
    InteractResult interactRobots(Robot& owner, Robot& target);
    MoveResult moveRobot(Robot& robot, int dx, int dy);
    bool moveRobotWithSpeed(Robot& robot, int dx, int dy);
    void killRobot(Robot& robot);
    const std::vector<std::unique_ptr<Robot>>& getRobots() const;
    std::vector<std::unique_ptr<Robot>>& getRobots();
    std::optional<std::reference_wrapper<Robot>> findRobotAt(
        const Point& point);
    bool hasRobotAt(const Point& point) const;

    void moveBots();

    void addFactory(std::unique_ptr<Factory> factory, const Point& point);
    const std::vector<std::unique_ptr<Factory>>& getFactories() const;

    void addPlayer(std::unique_ptr<Player> player);
    std::unique_ptr<Player> takePlayer();
    Player& getPlayer();
    const Player& getPlayer() const;
    bool movePlayer(int dx, int dy);

    bool isInside(const Point& point) const;

    const std::vector<int>& getDistanceMap();

    void markSeen();

    void grantExp(Robot& owner, int amount);

    LevelResult getLevelResult() const;
    LevelResult endTurn();
};
