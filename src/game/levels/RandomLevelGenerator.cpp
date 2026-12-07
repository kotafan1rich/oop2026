#include "game/levels/RandomLevelGenerator.hpp"

#include <algorithm>
#include <limits>
#include <sstream>
#include <stdexcept>

#include "game/RandomState.hpp"
#include "game/abilities/Heal.hpp"
#include "game/abilities/Teleport.hpp"

RandomLevelGenerator::RandomLevelGenerator()
    : generator_(std::random_device{}()) {
}

LevelGeneratorState RandomLevelGenerator::getState() const {
    std::ostringstream state;
    state << generator_;
    return {randomModeName, {}, state.str(), statusGenerator_.getRandomState()};
}

void RandomLevelGenerator::restoreState(const LevelGeneratorState& state) {
    std::mt19937 generator = readRandomState(state.randomState);
    statusGenerator_.setRandomState(state.statusRandomState);
    generator_ = generator;
}

Point RandomLevelGenerator::generate(World& world, int level) {
    createTerrain(world);
    createPaths(world);
    createFactory(world, level);
    createRobots(world, level);
    statusGenerator_.generate(world, level);
    return initialPlayerPosition;
}

void RandomLevelGenerator::createTerrain(World& world) {
    std::uniform_int_distribution<int> choice(0, percentageBase - 1);
    for (int y = 0; y < world.getHeight(); y++) {
        for (int x = 0; x < world.getWidth(); x++) {
            Cell& cell = world.getCell(Point(x, y));
            bool border = x == 0 || y == 0 || x == world.getWidth() - 1 ||
                          y == world.getHeight() - 1;
            int terrain = choice(generator_);

            if (border || terrain < randomWallPercent) {
                cell.setTerrainType(TerrainType::Wall);
                cell.setMovementCost(impassableMovementCost);
            } else if (terrain < randomWallPercent + randomSwampPercent) {
                cell.setTerrainType(TerrainType::Swamp);
                cell.setMovementCost(swampMovementCost);
            }
        }
    }
}

void RandomLevelGenerator::makeFloor(World& world, int x, int y) {
    Cell& cell = world.getCell(Point(x, y));
    cell.setTerrainType(TerrainType::Floor);
    cell.setMovementCost(defaultMovementCost);
}

void RandomLevelGenerator::createPaths(World& world) {
    for (int x = 1; x < world.getWidth() - 1; x++) {
        makeFloor(world, x, 1);
        makeFloor(world, x, world.getHeight() - 2);
    }

    for (int y = 1; y < world.getHeight() - 1; y++) {
        makeFloor(world, 1, y);
    }
}

RobotConfig RandomLevelGenerator::getEnemyConfig(int level) const {
    int upgrades = level - 1;
    RobotConfig config;
    config.level = level;
    config.attack = defaultAttack + upgrades * attackPerLevel;
    config.maxHealth = maxHealth + upgrades * healthPerLevel;
    config.maxEnergy = defaultMaxEnergy + upgrades * energyPerLevel;
    return config;
}

void RandomLevelGenerator::createFactory(World& world, int level) {
    int x = world.getWidth() - defaultFactorySize - 1;
    int y = world.getHeight() - defaultFactorySize - 1;
    for (int dy = y - 1; dy < y + defaultFactorySize; dy++) {
        for (int dx = x - 1; dx < x + defaultFactorySize; dx++) {
            makeFloor(world, dx, dy);
        }
    }

    auto factory = std::make_unique<Factory>(getEnemyConfig(level));
    world.addFactory(std::move(factory), Point(x, y));
}

std::vector<Point> RandomLevelGenerator::getSpawnPoints(const World& world) {
    PathFinder pathFinder(world);
    pathFinder.buildDistanceMap(initialPlayerPosition);
    const std::vector<int>& distances = pathFinder.getDistanceMap();
    std::vector<Point> points;
    for (int y = 1; y < world.getHeight() - 1; y++) {
        for (int x = 1; x < world.getWidth() - 1; x++) {
            Point point(x, y);
            const Cell& cell = world.getCell(point);
            int distance = distances[y * world.getWidth() + x];
            if (point != initialPlayerPosition && cell.isWalkable() &&
                !cell.isTaken() &&
                distance != std::numeric_limits<int>::max()) {
                points.push_back(point);
            }
        }
    }

    std::shuffle(points.begin(), points.end(), generator_);
    return points;
}

void RandomLevelGenerator::createRobots(World& world, int level) {
    std::vector<Point> points = getSpawnPoints(world);
    if (points.size() < randomEnemyCount) {
        throw std::logic_error(notEnoughSpawnCellsText);
    }

    for (int i = 0; i < randomEnemyCount; i++) {
        createRobot(world, points[i], level);
    }
}

void RandomLevelGenerator::createRobot(World& world, const Point& point,
                                       int level) {
    RobotConfig config = getEnemyConfig(level);
    auto robot = std::make_unique<Robot>();
    robot->setPosition(point);
    robot->setLevel(config.level);
    robot->setAttack(config.attack);
    robot->setMaxHealth(config.maxHealth);
    robot->setHealth(config.maxHealth);
    robot->setMaxEnergy(config.maxEnergy);
    robot->setEnergy(config.maxEnergy);
    std::uniform_int_distribution<int> choice(0, 1);
    if (choice(generator_) == 0) {
        robot->addAbility(std::make_unique<Heal>());
    } else {
        robot->addAbility(std::make_unique<Teleport>());
    }

    world.addRobot(std::move(robot));
}
