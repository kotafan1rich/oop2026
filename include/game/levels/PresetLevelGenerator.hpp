#pragma once

#include <vector>

#include "game/levels/CellStatusGenerator.hpp"
#include "game/levels/LevelGeneratorState.hpp"
#include "game/world/World.hpp"

constexpr int presetLayoutMinimumSize = 12;
constexpr int initialFactoryRobotHealth = 70;
constexpr int initialFactorySpawnInterval = 20;

const Point initialFactoryPosition(27, 27);
const std::vector<Point> initialEnemyPositions{Point(16, 16), Point(11, 16)};
const std::vector<Point> initialFriendlyPositions{Point(3, 1), Point(15, 10),
                                                  Point(24, 24)};

class PresetLevelGenerator {
   private:
    CellStatusGenerator statusGenerator_;

    void makeObstacle(World& world, int x, int y);
    void makeSwamp(World& world, int x, int y);
    void createBorders(World& world);
    void createWalls(World& world);
    void createVerticalWalls(World& world);
    void createMiddleWall(World& world);
    void createInnerWalls(World& world);
    void createSwamps(World& world);
    void createLeftSwamp(World& world);
    void createMiddleSwamp(World& world);
    void createRightSwamp(World& world);
    void createRobots(World& world, int level);
    void createRobot(World& world, const Point& point, Team team, int level);
    void createFactory(World& world, int level);

   public:
    Point generate(World& world, int level);
    LevelGeneratorState getState() const;
    void restoreState(const LevelGeneratorState& state);
};
