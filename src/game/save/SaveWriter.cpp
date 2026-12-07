#include "game/save/SaveWriter.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <system_error>

void SaveWriter::save(const std::string& path, const World& world,
                      const SaveInfo& info) const {
    std::string temporaryPath = path + saveTemporarySuffix;
    try {
        writeFile(temporaryPath, world, info);
        std::filesystem::rename(temporaryPath, path);
    } catch (const std::exception&) {
        std::error_code error;
        if (std::filesystem::is_regular_file(temporaryPath, error)) {
            std::filesystem::remove(temporaryPath, error);
        }

        throw;
    }
}

void SaveWriter::writeFile(const std::string& path, const World& world,
                           const SaveInfo& info) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error(saveOpenErrorText);
    }

    nlohmann::json data = nlohmann::json::object();
    data[saveVersionField] = saveFormatVersion;

    data[saveGameField] = makeGame(info);
    data[saveWorldField] = makeWorld(world);

    file << data.dump(saveJsonIndentation) << '\n';

    file.close();
    if (!file) {
        throw std::runtime_error(saveWriteErrorText);
    }
}

nlohmann::json SaveWriter::makeGame(const SaveInfo& info) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveModeField] = info.generator.mode;
    data[saveLevelNumberField] = info.levelNumber;
    data[saveLevelCountField] = info.levelCount;
    data[saveHeightField] = info.height;
    data[saveWidthField] = info.width;
    data[saveBacklightModeField] = info.backlightMode;
    data[saveSourceField] = info.generator.filePath;
    data[saveGeneratorRandomField] = info.generator.randomState;
    data[saveStatusRandomField] = info.generator.statusRandomState;
    return data;
}

nlohmann::json SaveWriter::makeWorld(const World& world) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveHeightField] = world.getHeight();
    data[saveWidthField] = world.getWidth();

    data[saveRandomField] = world.getRandomState();

    data[saveCellsField] = makeCells(world);
    data[savePlayerField] = makePlayer(world.getPlayer());
    data[saveRobotsField] = makeRobots(world);
    data[saveFactoriesField] = makeFactories(world);
    data[saveEventsField] = makeEvents(world);
    return data;
}

nlohmann::json SaveWriter::makeCells(const World& world) const {
    nlohmann::json cells = nlohmann::json::array();
    for (int y = 0; y < world.getHeight(); y++) {
        for (int x = 0; x < world.getWidth(); x++) {
            cells.push_back(makeCell(world.getCell(Point(x, y)), x, y));
        }
    }

    return cells;
}

nlohmann::json SaveWriter::makeCell(const Cell& cell, int x, int y) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveXField] = x;
    data[saveYField] = y;
    data[saveTerrainField] = static_cast<int>(cell.getTerrainType());
    data[saveMovementCostField] = cell.getMovementCost();
    data[saveSeenField] = cell.isSeen();
    data[saveOccupantField] = static_cast<int>(cell.getOccupantType());

    data[saveStatusesField] = nlohmann::json::array();
    for (const StatusConfig& status : cell.statuses()) {
        data[saveStatusesField].push_back(makeStatusConfig(status));
    }

    return data;
}

nlohmann::json SaveWriter::makePlayer(const Player& player) const {
    nlohmann::json data = makeRobot(player);

    data[saveExperienceField] = player.getExperience();
    data[saveVisibilityRadiusField] = player.getVisibiltyRadius();
    data[saveItemsField] = makeItems(player);
    return data;
}

nlohmann::json SaveWriter::makeRobot(const Robot& robot) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveXField] = robot.getX();
    data[saveYField] = robot.getY();

    data[saveTeamField] = static_cast<int>(robot.getTeam());
    data[saveLevelField] = robot.getLevel();

    data[saveHealthField] = robot.getHealth();
    data[saveMaxHealthField] = robot.getMaxHealth();
    data[saveBaseAttackField] = robot.getBaseAttack();
    data[saveSpeedField] = robot.getSpeed();
    data[saveEnergyField] = robot.getEnergy();
    data[saveMaxEnergyField] = robot.getMaxEnergy();
    data[saveHealCountField] = robot.getHealCount();

    data[saveAbilitiesField] = nlohmann::json::array();
    for (const auto& ability : robot.getAllAbilities()) {
        data[saveAbilitiesField].push_back(makeAbility(*ability));
    }

    data[saveStatusesField] = makeStatuses(robot.getAllStatuses());
    data[savePendingStatusesField] = makeStatuses(robot.getPendingStatuses());
    return data;
}

nlohmann::json SaveWriter::makeRobots(const World& world) const {
    nlohmann::json robots = nlohmann::json::array();
    for (const auto& robot : world.getRobots()) {
        if (robot) {
            robots.push_back(makeRobot(*robot));
        }
    }

    return robots;
}

nlohmann::json SaveWriter::makeAbility(const Ability& ability) const {
    AbilityState state = ability.getState();
    nlohmann::json data = nlohmann::json::object();
    data[saveTypeField] = static_cast<int>(state.type);
    data[saveCostField] = state.cost;
    data[saveRangeField] = state.range;
    data[savePowerField] = state.power;
    data[saveAppliedStatusField] = nullptr;
    if (state.appliedStatus) {
        data[saveAppliedStatusField] = makeStatusConfig(*state.appliedStatus);
    }

    return data;
}

nlohmann::json SaveWriter::makeStatusConfig(const StatusConfig& status) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveTypeField] = static_cast<int>(status.stausType);
    data[saveTurnsField] = status.turns;
    data[saveValueField] = status.value;
    return data;
}

nlohmann::json SaveWriter::makeStatuses(
    const std::vector<std::unique_ptr<Status>>& statuses) const {
    nlohmann::json result = nlohmann::json::array();
    for (const auto& status : statuses) {
        StatusState state = status->getState();
        nlohmann::json data = nlohmann::json::object();
        data[saveTypeField] = static_cast<int>(state.type);
        data[saveTurnsField] = state.turns;
        data[saveValueField] = state.value;
        data[saveConsumedField] = state.consumed;
        result.push_back(data);
    }

    return result;
}

nlohmann::json SaveWriter::makeItems(const Player& player) const {
    nlohmann::json items = nlohmann::json::array();
    for (ItemType type : availableItemTypes) {
        nlohmann::json item = nlohmann::json::object();
        item[saveTypeField] = static_cast<int>(type);
        item[saveCountField] = player.getItemCount(type);
        items.push_back(item);
    }

    return items;
}

nlohmann::json SaveWriter::makeFactories(const World& world) const {
    nlohmann::json factories = nlohmann::json::array();
    for (const auto& factory : world.getFactories()) {
        if (factory) {
            factories.push_back(makeFactory(*factory));
        }
    }

    return factories;
}

nlohmann::json SaveWriter::makeFactory(const Factory& factory) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveXField] = factory.getX();
    data[saveYField] = factory.getY();
    data[saveHeightField] = factory.getHeight();
    data[saveWidthField] = factory.getWidth();
    data[saveSpawnIntervalField] = factory.getSpawnInterval();
    data[saveStepCounterField] = factory.getStepCounter();
    data[saveRobotConfigField] = makeRobotConfig(factory.getRobotConfig());
    return data;
}

nlohmann::json SaveWriter::makeRobotConfig(const RobotConfig& config) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveAttackField] = config.attack;
    data[saveSpeedField] = config.speed;
    data[saveMaxEnergyField] = config.maxEnergy;
    data[saveMaxHealthField] = config.maxHealth;
    data[saveAbilityField] = static_cast<int>(config.ability);
    data[saveLevelField] = config.level;
    return data;
}

nlohmann::json SaveWriter::makeEvents(const World& world) const {
    std::queue<GameEvent> events = world.getEvents();
    nlohmann::json data = nlohmann::json::array();
    while (!events.empty()) {
        data.push_back(makeEvent(events.front()));
        events.pop();
    }

    return data;
}

nlohmann::json SaveWriter::makeEvent(const GameEvent& event) const {
    nlohmann::json data = nlohmann::json::object();
    data[saveTypeField] = static_cast<int>(event.eventType);
    data[savePointField] = nullptr;
    if (event.point) {
        data[savePointField] = nlohmann::json::object();
        data[savePointField][saveXField] = event.point->getX();
        data[savePointField][saveYField] = event.point->getY();
    }

    return data;
}
