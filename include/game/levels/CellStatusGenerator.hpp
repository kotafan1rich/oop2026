#pragma once

#include <random>

#include "game/world/World.hpp"

constexpr int initialStatusCellPercent = 15;
constexpr int percentageBase = 100;
constexpr int statusCellsPerLevel = 5;
constexpr double oneCellStatusWeight = 12;
constexpr double twoCellStatusesWeight = 3;
constexpr int cellBurningDuration = 3;
constexpr int cellShieldAmount = 20;

class CellStatusGenerator {
   private:
    std::mt19937 generator_;

    std::vector<Point> getWalkableCells(const World& world) const;
    void fillCell(Cell& cell);

   public:
    CellStatusGenerator();
    void generate(World& world, int level);
    std::string getRandomState() const;
    void setRandomState(const std::string& state);
};
