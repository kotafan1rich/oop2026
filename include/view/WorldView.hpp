#pragma once

#include <vector>

enum class ViewTerrain {
    Floor,
    Wall,
    Swamp
};

enum class ViewStatus {
    Slowdown,
    Overload,
    Burning,
    Shield,
    AttackBoost
};

struct CellView {
    ViewTerrain terrain = ViewTerrain::Floor;
    bool seen = false;
    bool visible = false;
    bool walkable = true;
    bool hasStatus = false;
    bool factory = false;
};

struct RobotView {
    int x = 0;
    int y = 0;
    bool dead = false;
    bool friendly = false;
    bool sameTeam = false;
};

struct PlayerView {
    int x = 0;
    int y = 0;
    bool dead = false;
    int health = 0;
    int maxHealth = 0;
    int energy = 0;
    int maxEnergy = 0;
    int level = 0;
    int experience = 0;
    int experienceToNextLevel = 0;
    int healthItems = 0;
    int energyItems = 0;
    int attackItems = 0;
    std::vector<ViewStatus> statuses;
};

struct WorldView {
    int width = 0;
    int height = 0;
    int levelNumber = 1;
    int levelCount = 1;
    std::vector<CellView> cells;
    std::vector<RobotView> robots;
    PlayerView player;
};
