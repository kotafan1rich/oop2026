#include "game/levels/PresetLevelGenerator.hpp"

#include <algorithm>
#include <array>

#include "game/statuses/Burning.hpp"
#include "game/statuses/Slowdown.hpp"

PresetLevelGenerator::PresetLevelGenerator()
    : generator_(std::random_device{}()) {}

void PresetLevelGenerator::generate(World& world) {
    createBorders(world);
    createWalls(world);
    createSwamps(world);
    createCellStatuses(world);
    createPlayer(world);
    createRobots(world);
    createFactory(world);
}

void PresetLevelGenerator::makeObstacle(World& world, int x, int y) {
    Cell& cell = world.getCell(Point(x, y));
    cell.setMovementCost(impassableMovementCost);
    cell.setTerrainType(TerrainType::Wall);
}

void PresetLevelGenerator::makeSwamp(World& world, int x, int y) {
    Cell& cell = world.getCell(Point(x, y));
    if (cell.isWalkable()) {
        cell.setMovementCost(swampMovementCost);
        cell.setTerrainType(TerrainType::Swamp);
    }
}

void PresetLevelGenerator::createBorders(World& world) {
    for (int x = 0; x < world.getWidth(); x++) {
        makeObstacle(world, x, 0);
        makeObstacle(world, x, world.getHeight() - 1);
    }
    for (int y = 0; y < world.getHeight(); y++) {
        makeObstacle(world, 0, y);
        makeObstacle(world, world.getWidth() - 1, y);
    }
}

void PresetLevelGenerator::createWalls(World& world) {
    if (world.getWidth() < presetLayoutMinimumSize ||
        world.getHeight() < presetLayoutMinimumSize) return;

    createVerticalWalls(world);
    createMiddleWall(world);
    createInnerWalls(world);
}

void PresetLevelGenerator::createVerticalWalls(World& world) {
    int leftWall = world.getWidth() / 3;
    int rightWall = world.getWidth() * 2 / 3;
    int middleRow = world.getHeight() / 2;
    int topPassage = world.getHeight() / 4;
    int bottomPassage = world.getHeight() * 3 / 4;
    for (int y = 2; y < world.getHeight() - 2; y++) {
        if (y != topPassage && y != topPassage + 1 && y != middleRow &&
            y != bottomPassage) {
            makeObstacle(world, leftWall, y);
        }
        if (y != topPassage && y != middleRow && y != bottomPassage - 1 &&
            y != bottomPassage) {
            makeObstacle(world, rightWall, y);
        }
    }
}

void PresetLevelGenerator::createMiddleWall(World& world) {
    int width = world.getWidth();
    int leftWall = width / 3;
    int rightWall = width * 2 / 3;
    int leftPassage = width / 4;
    int rightPassage = width * 3 / 4;
    int middleRow = world.getHeight() / 2;
    for (int x = 2; x < width - 2; x++) {
        if (x != leftPassage && x != leftPassage + 1 && x != leftWall &&
            x != width / 2 && x != rightWall && x != rightPassage &&
            x != rightPassage + 1) {
            makeObstacle(world, x, middleRow);
        }
    }
}

void PresetLevelGenerator::createInnerWalls(World& world) {
    int width = world.getWidth();
    int leftWall = width / 3;
    int rightWall = width * 2 / 3;
    int upperRow = world.getHeight() / 4;
    int lowerRow = world.getHeight() * 3 / 4;
    for (int x = leftWall + 3; x < rightWall - 2; x++) {
        if (x != width / 2) makeObstacle(world, x, upperRow);
    }
    for (int x = leftWall + 2; x < rightWall - 2; x++) {
        if (x != width / 2 && x != width / 2 + 1) {
            makeObstacle(world, x, lowerRow);
        }
    }
}

void PresetLevelGenerator::createSwamps(World& world) {
    if (world.getWidth() < presetLayoutMinimumSize ||
        world.getHeight() < presetLayoutMinimumSize) return;

    createLeftSwamp(world);
    createMiddleSwamp(world);
    createRightSwamp(world);
}

void PresetLevelGenerator::createLeftSwamp(World& world) {
    int topPassage = world.getHeight() / 4;
    int middleRow = world.getHeight() / 2;
    int leftWall = world.getWidth() / 3;
    for (int y = topPassage + 2; y < middleRow - 1; y++) {
        for (int x = 2; x < leftWall - 1; x++) {
            if ((x + y) % 3 != 0) makeSwamp(world, x, y);
        }
    }
}

void PresetLevelGenerator::createMiddleSwamp(World& world) {
    int middleRow = world.getHeight() / 2;
    int bottomPassage = world.getHeight() * 3 / 4;
    int leftWall = world.getWidth() / 3;
    int rightWall = world.getWidth() * 2 / 3;
    for (int y = middleRow + 2; y < bottomPassage - 1; y++) {
        for (int x = leftWall + 2; x < rightWall - 2; x++) {
            if ((x + 2 * y) % 4 != 0) makeSwamp(world, x, y);
        }
    }
}

void PresetLevelGenerator::createRightSwamp(World& world) {
    int topPassage = world.getHeight() / 4;
    int rightWall = world.getWidth() * 2 / 3;
    for (int y = 2; y < topPassage - 1; y++) {
        for (int x = rightWall + 2; x < world.getWidth() - 2; x++) {
            if ((2 * x + y) % 3 != 0) makeSwamp(world, x, y);
        }
    }
}

void PresetLevelGenerator::createCellStatuses(World& world) {
    for (int y = 0; y < world.getHeight(); y++) {
        for (int x = 0; x < world.getWidth(); x++) {
            Cell& cell = world.getCell(Point(x, y));
            if (cell.isWalkable()) fillCellStatuses(cell);
        }
    }
}

void PresetLevelGenerator::fillCellStatuses(Cell& cell) {
    std::discrete_distribution<int> statusCount(
        {noCellStatusWeight, oneCellStatusWeight, twoCellStatusesWeight});
    int count = statusCount(generator_);
    if (count == 0) return;

    std::uniform_int_distribution<std::size_t> itemChoice(
        0, availableItemTypes.size() - 1);
    std::array<StatusConfig, 5> statuses = {{
        {StatusType::Slowdown, defaultSlowdownDuration, 0},
        {StatusType::Overload, 0, 0},
        {StatusType::Burning, cellBurningDuration, defaultBurningDamage},
        {StatusType::Shield, 0, cellShieldAmount},
        {StatusType::ItemPickup, 0,
         static_cast<int>(availableItemTypes[itemChoice(generator_)])},
    }};
    std::shuffle(statuses.begin(), statuses.end(), generator_);
    for (int i = 0; i < count; i++) cell.addStatus(statuses[i]);
}

void PresetLevelGenerator::createPlayer(World& world) {
    auto player = std::make_unique<Player>();
    player->setPosition(initialPlayerPosition);
    player->setAttack(initialPlayerAttack);
    world.addPlayer(std::move(player));
}

void PresetLevelGenerator::createRobots(World& world) {
    for (const Point& point : initialEnemyPositions) {
        createRobot(world, point, Team::Enemy);
    }
    for (const Point& point : initialFriendlyPositions) {
        createRobot(world, point, Team::Friend);
    }
}

void PresetLevelGenerator::createRobot(World& world, const Point& point,
                                        Team team) {
    auto robot = std::make_unique<Robot>();
    robot->setPosition(point);
    robot->setTeam(team);
    world.addRobot(std::move(robot));
}

void PresetLevelGenerator::createFactory(World& world) {
    RobotConfig robotConfig;
    robotConfig.maxHealth = initialFactoryRobotHealth;
    auto factory = std::make_unique<Factory>(robotConfig);
    factory->setSpawnInterval(initialFactorySpawnInterval);
    world.addFactory(std::move(factory), initialFactoryPosition);
}
