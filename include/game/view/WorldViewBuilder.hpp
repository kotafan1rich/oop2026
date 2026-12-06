#pragma once

#include "game/world/World.hpp"
#include "view/WorldView.hpp"

class WorldViewBuilder {
   private:
    ViewTerrain getTerrain(TerrainType terrain) const;
    CellView buildCell(const Cell& cell, bool visible) const;
    std::vector<CellView> buildCells(const World& world) const;
    std::vector<RobotView> buildRobots(const World& world) const;
    PlayerView buildPlayer(const Player& player) const;
    std::vector<ViewStatus> buildStatuses(const Player& player) const;

   public:
    WorldView build(const World& world) const;
};
