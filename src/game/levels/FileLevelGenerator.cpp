#include "game/levels/FileLevelGenerator.hpp"

#include <stdexcept>

#include "game/abilities/Heal.hpp"
#include "game/abilities/Teleport.hpp"

FileLevelGenerator::FileLevelGenerator(const std::string& path) : path_(path) {
}

LevelGeneratorState FileLevelGenerator::getState() const {
    return {fileModeName, path_, {}, {}};
}

void FileLevelGenerator::restoreState(const LevelGeneratorState& state) {
    path_ = state.filePath;
}

int FileLevelGenerator::readInteger(const nlohmann::json& data,
                                    const std::string& field, int minimum,
                                    int maximum) const {
    const nlohmann::json& number = data.at(field);
    if (!number.is_number_integer()) {
        throw std::runtime_error(fileIntegerErrorText + field);
    }

    if (number.is_number_unsigned() &&
        (maximum < 0 || number.get<unsigned long long>() >
                            static_cast<unsigned long long>(maximum))) {
        throw std::runtime_error(fileIntegerErrorText + field);
    }

    long long value = number.get<long long>();
    if (value < minimum || value > maximum) {
        throw std::runtime_error(fileIntegerErrorText + field);
    }

    return static_cast<int>(value);
}

Point FileLevelGenerator::generate(World& world, int level) {
    std::ifstream file(path_);
    if (!file.is_open()) {
        throw std::runtime_error(fileOpenErrorText + path_);
    }

    try {
        nlohmann::json data = nlohmann::json::parse(file);
        if (file.bad()) {
            throw std::runtime_error(fileFormatErrorText);
        }

        return readLevels(data, world, level);
    } catch (const nlohmann::json::exception& error) {
        throw std::runtime_error(fileFormatErrorText + ": " + error.what());
    }
}

Point FileLevelGenerator::readLevels(const nlohmann::json& data, World& world,
                                     int level) const {
    const nlohmann::json& levels = data.at(fileLevelsField);
    if (!levels.is_array() || levels.empty() ||
        levels.size() > maximumFileLevels) {
        throw std::runtime_error(fileFormatErrorText);
    }

    int count = static_cast<int>(levels.size());
    if (level < 1 || level > count) {
        throw std::runtime_error(fileLevelErrorText);
    }

    Point start(0, 0);
    for (int number = 1; number <= count; number++) {
        if (number == level) {
            start = readLevel(levels[number - 1], world, number);
        } else {
            World other(minHeight, minWidth);
            readLevel(levels[number - 1], other, number);
        }
    }

    return start;
}

void FileLevelGenerator::readSize(const nlohmann::json& data,
                                  World& world) const {
    int height = readInteger(data, fileHeightField, minHeight, maxHeight);
    int width = readInteger(data, fileWidthField, minWidth, maxWidth);
    world.resize(height, width);
}

Point FileLevelGenerator::readLevel(const nlohmann::json& data, World& world,
                                    int level) const {
    readSize(data, world);
    std::vector<std::string> map = readMap(data, world);
    Point start = findPlayer(map);
    createEntities(world, map, level);
    readStatuses(data, world);
    const Cell& cell = world.getCell(start);
    if (!cell.isWalkable() || cell.isTaken()) {
        throw std::runtime_error(fileStartErrorText);
    }

    return start;
}

std::vector<std::string> FileLevelGenerator::readMap(const nlohmann::json& data,
                                                     World& world) const {
    const nlohmann::json& rows = data.at(fileMapField);
    if (!rows.is_array() ||
        rows.size() != static_cast<std::size_t>(world.getHeight())) {
        throw std::runtime_error(fileRowErrorText);
    }

    std::vector<std::string> map;
    for (int y = 0; y < world.getHeight(); y++) {
        if (!rows[y].is_string()) {
            throw std::runtime_error(fileRowErrorText);
        }

        std::string row = rows[y].get<std::string>();
        if (row.size() != static_cast<std::size_t>(world.getWidth())) {
            throw std::runtime_error(fileRowErrorText);
        }

        for (int x = 0; x < world.getWidth(); x++) {
            setTerrain(world.getCell(Point(x, y)), row[x]);
        }

        map.push_back(row);
    }

    return map;
}

void FileLevelGenerator::setTerrain(Cell& cell, char symbol) const {
    switch (symbol) {
        case fileWallSymbol:
            cell.setTerrainType(TerrainType::Wall);
            cell.setMovementCost(impassableMovementCost);
            break;
        case fileSwampSymbol:
            cell.setTerrainType(TerrainType::Swamp);
            cell.setMovementCost(swampMovementCost);
            break;
        case fileFloorSymbol:
        case filePlayerSymbol:
        case fileEnemyHealSymbol:
        case fileEnemyTeleportSymbol:
        case fileFriendlySymbol:
        case fileFactorySymbol:
            break;
        default:
            throw std::runtime_error(fileSymbolErrorText);
    }
}

Point FileLevelGenerator::findPlayer(
    const std::vector<std::string>& map) const {
    Point start(-1, -1);
    for (int y = 0; y < static_cast<int>(map.size()); y++) {
        for (int x = 0; x < static_cast<int>(map[y].size()); x++) {
            if (map[y][x] != filePlayerSymbol) {
                continue;
            }

            if (start.getX() >= 0) {
                throw std::runtime_error(filePlayerErrorText);
            }

            start = Point(x, y);
        }
    }

    if (start.getX() < 0) {
        throw std::runtime_error(filePlayerErrorText);
    }

    return start;
}

RobotConfig FileLevelGenerator::getRobotConfig(int level) const {
    RobotConfig config;
    config.level = level;
    config.attack = defaultAttack + (level - 1) * attackPerLevel;
    config.maxHealth = maxHealth + (level - 1) * healthPerLevel;
    config.maxEnergy = defaultMaxEnergy + (level - 1) * energyPerLevel;
    return config;
}

void FileLevelGenerator::createEntities(World& world,
                                        const std::vector<std::string>& map,
                                        int level) const {
    for (int y = 0; y < world.getHeight(); y++) {
        for (int x = 0; x < world.getWidth(); x++) {
            char symbol = map[y][x];
            Point point(x, y);
            if (symbol == fileFactorySymbol) {
                createFactory(world, point, level);
            } else if (symbol == fileEnemyHealSymbol ||
                       symbol == fileEnemyTeleportSymbol ||
                       symbol == fileFriendlySymbol) {
                createRobot(world, point, symbol, level);
            }
        }
    }
}

void FileLevelGenerator::createRobot(World& world, const Point& point,
                                     char symbol, int level) const {
    bool friendly = symbol == fileFriendlySymbol;
    RobotConfig config = getRobotConfig(friendly ? defaultLevel : level);
    auto robot = std::make_unique<Robot>();
    robot->setPosition(point);
    robot->setTeam(friendly ? Team::Friend : Team::Enemy);
    robot->setLevel(config.level);
    robot->setAttack(config.attack);
    robot->setMaxHealth(config.maxHealth);
    robot->setHealth(config.maxHealth);
    robot->setMaxEnergy(config.maxEnergy);
    robot->setEnergy(config.maxEnergy);
    if (symbol == fileEnemyHealSymbol) {
        robot->addAbility(std::make_unique<Heal>());
    }

    if (symbol == fileEnemyTeleportSymbol) {
        robot->addAbility(std::make_unique<Teleport>());
    }

    std::size_t count = world.getRobots().size();
    world.addRobot(std::move(robot));
    if (world.getRobots().size() == count) {
        throw std::runtime_error(filePlacementErrorText);
    }
}

void FileLevelGenerator::createFactory(World& world, const Point& point,
                                       int level) const {
    auto factory = std::make_unique<Factory>(getRobotConfig(level));
    std::size_t count = world.getFactories().size();
    world.addFactory(std::move(factory), point);
    if (world.getFactories().size() == count) {
        throw std::runtime_error(filePlacementErrorText);
    }
}

StatusType FileLevelGenerator::getStatusType(const std::string& name) const {
    if (name == slowdownFileName) {
        return StatusType::Slowdown;
    }

    if (name == overloadFileName) {
        return StatusType::Overload;
    }

    if (name == burningFileName) {
        return StatusType::Burning;
    }

    if (name == shieldFileName) {
        return StatusType::Shield;
    }

    if (name == itemPickupFileName) {
        return StatusType::ItemPickup;
    }

    throw std::runtime_error(fileStatusErrorText);
}

bool FileLevelGenerator::isItemValue(int value) const {
    for (ItemType type : availableItemTypes) {
        if (static_cast<int>(type) == value) {
            return true;
        }
    }

    return false;
}

bool FileLevelGenerator::isValidStatus(const StatusConfig& status) const {
    if (status.turns < 0 || status.turns > maximumFileStatusParameter ||
        status.value < 0 || status.value > maximumFileStatusParameter) {
        return false;
    }

    switch (status.stausType) {
        case StatusType::Slowdown:
            return status.turns > 0 && status.value == 0;
        case StatusType::Overload:
            return status.turns == 0 && status.value == 0;
        case StatusType::Burning:
            return status.turns > 0 && status.value > 0;
        case StatusType::Shield:
            return status.turns == 0 && status.value > 0;
        case StatusType::ItemPickup:
            return status.turns == 0 && isItemValue(status.value);
        default:
            return false;
    }
}

void FileLevelGenerator::addStatus(Cell& cell,
                                   const StatusConfig& status) const {
    if (!cell.isWalkable() || cell.statuses().size() >= maximumCellStatuses) {
        throw std::runtime_error(fileStatusCellErrorText);
    }

    for (const StatusConfig& current : cell.statuses()) {
        if (current.stausType == status.stausType) {
            throw std::runtime_error(fileStatusCellErrorText);
        }
    }

    cell.addStatus(status);
}

void FileLevelGenerator::readStatus(const nlohmann::json& data,
                                    World& world) const {
    int x = readInteger(data, fileXField, 0, world.getWidth() - 1);
    int y = readInteger(data, fileYField, 0, world.getHeight() - 1);
    std::string name = data.at(fileTypeField).get<std::string>();
    int turns =
        readInteger(data, fileTurnsField, 0, maximumFileStatusParameter);
    int value =
        readInteger(data, fileValueField, 0, maximumFileStatusParameter);
    StatusConfig status{getStatusType(name), turns, value};
    if (!isValidStatus(status)) {
        throw std::runtime_error(fileStatusErrorText);
    }

    addStatus(world.getCell(Point(x, y)), status);
}

void FileLevelGenerator::readStatuses(const nlohmann::json& data,
                                      World& world) const {
    const nlohmann::json& statuses = data.at(fileStatusesField);
    int maximum = world.getWidth() * world.getHeight() * maximumCellStatuses;
    if (!statuses.is_array() ||
        statuses.size() > static_cast<std::size_t>(maximum)) {
        throw std::runtime_error(fileStatusErrorText);
    }

    for (const nlohmann::json& status : statuses) {
        readStatus(status, world);
    }
}
