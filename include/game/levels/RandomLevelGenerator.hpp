#pragma once

#include <random>
#include <string>
#include <vector>

#include "game/levels/CellStatusGenerator.hpp"
#include "game/levels/LevelGeneratorState.hpp"
#include "game/world/World.hpp"

constexpr int randomWallPercent = 15;
constexpr int randomSwampPercent = 20;
constexpr int randomEnemyCount = 2;
const std::string notEnoughSpawnCellsText =
    "Not enough reachable cells for enemies";

class RandomLevelGenerator {
   private:
    std::mt19937 generator_;
    CellStatusGenerator statusGenerator_;

    void createTerrain(World& world);
    void createPaths(World& world);
    void makeFloor(World& world, int x, int y);
    void createFactory(World& world, int level);
    std::vector<Point> getSpawnPoints(const World& world);
    RobotConfig getEnemyConfig(int level) const;
    void createRobots(World& world, int level);
    void createRobot(World& world, const Point& point, int level);

   public:
    RandomLevelGenerator();
    Point generate(World& world, int level);
    LevelGeneratorState getState() const;
    void restoreState(const LevelGeneratorState& state);
};
