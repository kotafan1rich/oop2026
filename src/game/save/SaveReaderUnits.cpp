#include "game/save/SaveReader.hpp"

#include <stdexcept>

void SaveReader::readRobotStats(const nlohmann::json& data,
                                Robot& robot) const {
    int team = readInt(data, saveTeamField, 0, static_cast<int>(Team::Enemy));
    robot.setTeam(static_cast<Team>(team));
    robot.setLevel(readInt(data, saveLevelField, 1, maximumSavedLevel));

    int health = readInt(data, saveMaxHealthField, 1, maximumSavedNumber);
    robot.setMaxHealth(health);
    robot.setHealth(readInt(data, saveHealthField, 0, health));
    robot.setAttack(readInt(data, saveBaseAttackField, 0, maximumSavedNumber));
    robot.setSpeed(readInt(data, saveSpeedField, 1, maximumSavedVisibility));

    int energy = readInt(data, saveMaxEnergyField, 1, maximumSavedNumber);
    robot.setMaxEnergy(energy);
    robot.setEnergy(readInt(data, saveEnergyField, 0, energy));
    robot.setHealCount(
        readInt(data, saveHealCountField, 1, maximumSavedNumber));
}

void SaveReader::readRobot(const nlohmann::json& data, Robot& robot,
                           const World& world) const {
    robot.setPosition(readPoint(data, world));
    readRobotStats(data, robot);
    readAbilities(data, robot);
    readStatuses(data, robot, saveStatusesField, false);
    readStatuses(data, robot, savePendingStatusesField, true);

    validateStatusTotals(robot);
}

void SaveReader::readPlayer(const nlohmann::json& data, World& world) const {
    auto player = std::make_unique<Player>();
    readRobot(data, *player, world);
    if (player->getTeam() != Team::Friend) {
        throw std::runtime_error(loadValueErrorText + saveTeamField);
    }

    int experienceLimit = player->expToNextLevel() - 1;
    player->setExperience(
        readInt(data, saveExperienceField, 0, experienceLimit));
    player->setVisibiltyRadius(
        readInt(data, saveVisibilityRadiusField, 1, maximumSavedVisibility));
    readItems(data, *player);

    const Cell& cell = world.getCell(player->getPosition());
    if (!cell.isWalkable() || cell.isTaken()) {
        throw std::runtime_error(loadPlacementErrorText);
    }

    world.addPlayer(std::move(player));
}

void SaveReader::readItems(const nlohmann::json& data, Player& player) const {
    const nlohmann::json& items =
        readArray(data, saveItemsField, availableItemTypes.size());
    if (items.size() != availableItemTypes.size()) {
        throw std::runtime_error(loadValueErrorText + saveItemsField);
    }

    std::vector<int> seen;
    for (const nlohmann::json& item : items) {
        int type = readInt(item, saveTypeField, 0, maximumSavedNumber);
        if (!isValidItem(type)) {
            throw std::runtime_error(loadValueErrorText + saveItemsField);
        }

        for (int previous : seen) {
            if (previous == type) {
                throw std::runtime_error(loadValueErrorText + saveItemsField);
            }
        }

        seen.push_back(type);
        int count = readInt(item, saveCountField, 0, maximumSavedItems);
        for (int i = 0; i < count; i++) {
            player.addItem(static_cast<ItemType>(type));
        }
    }
}

void SaveReader::readRobots(const nlohmann::json& data, World& world) const {
    int maximum = world.getHeight() * world.getWidth();
    const nlohmann::json& robots = readArray(data, saveRobotsField, maximum);
    for (const nlohmann::json& item : robots) {
        auto robot = std::make_unique<Robot>();
        readRobot(item, *robot, world);
        const Cell& cell = world.getCell(robot->getPosition());
        if (!cell.isWalkable() || cell.isTaken()) {
            throw std::runtime_error(loadPlacementErrorText);
        }

        world.addRobot(std::move(robot));
    }
}

RobotConfig SaveReader::readRobotConfig(const nlohmann::json& data) const {
    RobotConfig config;
    config.attack = readInt(data, saveAttackField, 0, maximumSavedNumber);
    config.speed = readInt(data, saveSpeedField, 1, maximumSavedVisibility);
    config.maxEnergy = readInt(data, saveMaxEnergyField, 1, maximumSavedNumber);
    config.maxHealth = readInt(data, saveMaxHealthField, 1, maximumSavedNumber);
    int ability = readInt(data, saveAbilityField, 0,
                          static_cast<int>(AbilityType::Teleport));
    config.ability = static_cast<AbilityType>(ability);
    config.level = readInt(data, saveLevelField, 1, maximumSavedLevel);
    return config;
}

void SaveReader::readFactory(const nlohmann::json& data, World& world) const {
    Point point = readPoint(data, world);
    int height =
        readInt(data, saveHeightField, 1, world.getHeight() - point.getY());
    int width =
        readInt(data, saveWidthField, 1, world.getWidth() - point.getX());
    RobotConfig config = readRobotConfig(data.at(saveRobotConfigField));
    auto factory = std::make_unique<Factory>(config, height, width);
    int interval = readInt(data, saveSpawnIntervalField, 1, maximumSavedNumber);
    factory->setSpawnInterval(interval);
    factory->setStepCounter(
        readInt(data, saveStepCounterField, 0, interval - 1));
    std::size_t count = world.getFactories().size();
    world.addFactory(std::move(factory), point);
    if (world.getFactories().size() == count) {
        throw std::runtime_error(loadPlacementErrorText);
    }
}

void SaveReader::readFactories(const nlohmann::json& data, World& world) const {
    int maximum = world.getHeight() * world.getWidth();
    const nlohmann::json& factories =
        readArray(data, saveFactoriesField, maximum);
    for (const nlohmann::json& factory : factories) {
        readFactory(factory, world);
    }
}
