#pragma once

#include <random>
#include <vector>

#include "game/world/World.hpp"

constexpr int presetLayoutMinimumSize = 12;
constexpr double noCellStatusWeight = 85;
constexpr double oneCellStatusWeight = 12;
constexpr double twoCellStatusesWeight = 3;
constexpr int cellBurningDuration = 3;
constexpr int cellShieldAmount = 20;
constexpr int initialPlayerAttack = 20;
constexpr int initialFactoryRobotHealth = 70;
constexpr int initialFactorySpawnInterval = 20;

const Point initialPlayerPosition(1, 1);
const Point initialFactoryPosition(27, 27);
const std::vector<Point> initialEnemyPositions{Point(16, 16), Point(11, 16)};
const std::vector<Point> initialFriendlyPositions{
    Point(3, 1), Point(15, 10), Point(24, 24)};

class PresetLevelGenerator {
   private:
    std::mt19937 generator_;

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
    void createCellStatuses(World& world);
    void fillCellStatuses(Cell& cell);
    void createPlayer(World& world);
    void createRobots(World& world);
    void createRobot(World& world, const Point& point, Team team);
    void createFactory(World& world);

   public:
    PresetLevelGenerator();
    void generate(World& world);
};
