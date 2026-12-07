#include "game/view/WorldViewBuilder.hpp"

WorldView WorldViewBuilder::build(const World& world) const {
    WorldView view;
    view.width = world.getWidth();
    view.height = world.getHeight();
    view.cells = buildCells(world);
    view.robots = buildRobots(world);
    view.player = buildPlayer(world.getPlayer());
    return view;
}

ViewTerrain WorldViewBuilder::getTerrain(TerrainType terrain) const {
    switch (terrain) {
        case TerrainType::Wall:
            return ViewTerrain::Wall;
        case TerrainType::Swamp:
            return ViewTerrain::Swamp;
        default:
            return ViewTerrain::Floor;
    }
}

CellView WorldViewBuilder::buildCell(const Cell& cell, bool visible) const {
    CellView view;
    view.terrain = getTerrain(cell.getTerrainType());
    view.seen = cell.isSeen();
    view.visible = visible;
    view.walkable = cell.isWalkable();
    view.hasStatus = cell.hasStatus();
    view.factory = cell.getOccupantType() == OccupantType::Factory;
    return view;
}

std::vector<CellView> WorldViewBuilder::buildCells(const World& world) const {
    std::vector<CellView> cells;
    const Player& player = world.getPlayer();
    for (int y = 0; y < world.getHeight(); y++) {
        for (int x = 0; x < world.getWidth(); x++) {
            Point point(x, y);
            cells.push_back(
                buildCell(world.getCell(point), player.isInRadius(point)));
        }
    }

    return cells;
}

std::vector<RobotView> WorldViewBuilder::buildRobots(const World& world) const {
    std::vector<RobotView> robots;
    const Player& player = world.getPlayer();
    for (const auto& robot : world.getRobots()) {
        if (!robot || !player.isInRadius(robot->getPosition())) {
            continue;
        }

        RobotView view;
        view.x = robot->getX();
        view.y = robot->getY();
        view.dead = robot->isDead();
        view.friendly = robot->getTeam() == Team::Friend;
        view.sameTeam = robot->getTeam() == player.getTeam();
        robots.push_back(view);
    }

    return robots;
}

PlayerView WorldViewBuilder::buildPlayer(const Player& player) const {
    PlayerView view;
    view.x = player.getX();
    view.y = player.getY();
    view.dead = player.isDead();
    view.health = player.getHealth();
    view.maxHealth = player.getMaxHealth();
    view.energy = player.getEnergy();
    view.maxEnergy = player.getMaxEnergy();
    view.level = player.getLevel();
    view.experience = player.getExperience();
    view.experienceToNextLevel = player.expToNextLevel();
    view.healthItems = player.getItemCount(ItemType::Health);
    view.energyItems = player.getItemCount(ItemType::Energy);
    view.attackItems = player.getItemCount(ItemType::Attack);
    view.statuses = buildStatuses(player);
    return view;
}

std::vector<ViewStatus> WorldViewBuilder::buildStatuses(
    const Player& player) const {
    std::vector<ViewStatus> statuses;
    for (const auto& status : player.getAllStatuses()) {
        if (status->isExpire()) {
            continue;
        }

        switch (status->getType()) {
            case StatusType::Slowdown:
                statuses.push_back(ViewStatus::Slowdown);
                break;
            case StatusType::Overload:
                statuses.push_back(ViewStatus::Overload);
                break;
            case StatusType::Burning:
                statuses.push_back(ViewStatus::Burning);
                break;
            case StatusType::Shield:
                statuses.push_back(ViewStatus::Shield);
                break;
            case StatusType::AttackBoost:
                statuses.push_back(ViewStatus::AttackBoost);
                break;
            case StatusType::ItemPickup:
                break;
        }
    }

    return statuses;
}
