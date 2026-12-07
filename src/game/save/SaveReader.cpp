#include "game/save/SaveReader.hpp"

#include <fstream>
#include <stdexcept>

#include "game/RandomState.hpp"
#include "game/levels/FileLevelGenerator.hpp"
#include "game/levels/PresetLevelGenerator.hpp"
#include "game/levels/RandomLevelGenerator.hpp"
#include "terminal/Renderer.hpp"

int SaveReader::readInt(const nlohmann::json& data, const std::string& field,
                        int minimum, int maximum) const {
    const nlohmann::json& number = data.at(field);
    if (!number.is_number_integer()) {
        throw std::runtime_error(loadValueErrorText + field);
    }

    if (number.is_number_unsigned() &&
        (maximum < 0 || number.get<unsigned long long>() >
                            static_cast<unsigned long long>(maximum))) {
        throw std::runtime_error(loadValueErrorText + field);
    }

    long long value = number.get<long long>();
    if (value < minimum || value > maximum) {
        throw std::runtime_error(loadValueErrorText + field);
    }

    return static_cast<int>(value);
}

bool SaveReader::readBool(const nlohmann::json& data,
                          const std::string& field) const {
    const nlohmann::json& value = data.at(field);
    if (!value.is_boolean()) {
        throw std::runtime_error(loadValueErrorText + field);
    }

    return value.get<bool>();
}

std::string SaveReader::readString(const nlohmann::json& data,
                                   const std::string& field) const {
    const nlohmann::json& value = data.at(field);
    if (!value.is_string()) {
        throw std::runtime_error(loadValueErrorText + field);
    }

    return value.get<std::string>();
}

const nlohmann::json& SaveReader::readArray(const nlohmann::json& data,
                                            const std::string& field,
                                            int maximum) const {
    const nlohmann::json& value = data.at(field);
    if (!value.is_array() || value.size() > static_cast<std::size_t>(maximum)) {
        throw std::runtime_error(loadValueErrorText + field);
    }

    return value;
}

std::unique_ptr<LoadedGame> SaveReader::load(const std::string& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error(loadOpenErrorText + path);
    }

    try {
        nlohmann::json data = nlohmann::json::parse(file);
        if (file.bad()) {
            throw std::runtime_error(loadFormatErrorText);
        }

        readInt(data, saveVersionField, saveFormatVersion, saveFormatVersion);
        auto loaded = std::make_unique<LoadedGame>();
        loaded->info = readInfo(data.at(saveGameField));
        loaded->world = readWorld(data.at(saveWorldField));
        if (loaded->info.generator.mode != fileModeName &&
            (loaded->info.height != loaded->world->getHeight() ||
             loaded->info.width != loaded->world->getWidth())) {
            throw std::runtime_error(loadValueErrorText + saveWorldField);
        }

        return loaded;
    } catch (const nlohmann::json::exception& error) {
        throw std::runtime_error(loadFormatErrorText + error.what());
    }
}

SaveInfo SaveReader::readInfo(const nlohmann::json& data) const {
    SaveInfo info;
    info.levelNumber =
        readInt(data, saveLevelNumberField, 1, maximumSavedLevel);
    info.levelCount = readInt(data, saveLevelCountField, 0, maximumSavedLevel);
    info.height = readInt(data, saveHeightField, minHeight, maxHeight);
    info.width = readInt(data, saveWidthField, minWidth, maxWidth);
    info.backlightMode = readInt(data, saveBacklightModeField, 0,
                                 static_cast<int>(BacklightMode::Count_) - 1);
    info.generator.mode = readString(data, saveModeField);
    info.generator.filePath = readString(data, saveSourceField);
    info.generator.randomState = readString(data, saveGeneratorRandomField);
    info.generator.statusRandomState = readString(data, saveStatusRandomField);

    validateInfo(info);
    validateGenerator(info);
    return info;
}

void SaveReader::validateInfo(const SaveInfo& info) const {
    const std::string& mode = info.generator.mode;
    if (mode != presetModeName && mode != randomModeName &&
        mode != endlessModeName && mode != fileModeName) {
        throw std::runtime_error(loadModeErrorText);
    }

    if ((mode == endlessModeName) != (info.levelCount == 0)) {
        throw std::runtime_error(loadModeErrorText);
    }

    if (info.levelCount > 0 && info.levelNumber > info.levelCount) {
        throw std::runtime_error(loadModeErrorText);
    }

    if (mode == fileModeName && info.levelCount > maximumFileLevels) {
        throw std::runtime_error(loadModeErrorText);
    }
}

void SaveReader::validateGenerator(const SaveInfo& info) const {
    const LevelGeneratorState& state = info.generator;
    if (state.mode == fileModeName) {
        if (state.filePath.empty() || !state.randomState.empty() ||
            !state.statusRandomState.empty()) {
            throw std::runtime_error(loadModeErrorText);
        }

        if (info.levelNumber < info.levelCount) {
            FileLevelGenerator generator(state.filePath);
            World other(info.height, info.width);
            generator.generate(other, info.levelCount);
        }
    } else {
        if (!state.filePath.empty()) {
            throw std::runtime_error(loadModeErrorText);
        }

        readRandomState(state.statusRandomState);
        if (state.mode == presetModeName) {
            if (!state.randomState.empty()) {
                throw std::runtime_error(loadModeErrorText);
            }

            if (info.levelNumber < info.levelCount) {
                PresetLevelGenerator generator;
                generator.restoreState(state);
                World other(info.height, info.width);
                generator.generate(other, info.levelNumber + 1);
            }
        } else {
            readRandomState(state.randomState);
        }
    }
}

std::unique_ptr<World> SaveReader::readWorld(const nlohmann::json& data) const {
    int height = readInt(data, saveHeightField, minHeight, maxHeight);
    int width = readInt(data, saveWidthField, minWidth, maxWidth);
    auto world = std::make_unique<World>(height, width);

    readCells(data, *world);
    readFactories(data, *world);
    readPlayer(data.at(savePlayerField), *world);
    readRobots(data, *world);

    readEvents(data, *world);
    validateCells(data, *world);
    world->setRandomState(readString(data, saveRandomField));
    return world;
}

Point SaveReader::readPoint(const nlohmann::json& data,
                            const World& world) const {
    int x = readInt(data, saveXField, 0, world.getWidth() - 1);
    int y = readInt(data, saveYField, 0, world.getHeight() - 1);
    return Point(x, y);
}

void SaveReader::readCells(const nlohmann::json& data, World& world) const {
    int count = world.getHeight() * world.getWidth();
    const nlohmann::json& cells = readArray(data, saveCellsField, count);
    if (cells.size() != static_cast<std::size_t>(count)) {
        throw std::runtime_error(loadCellErrorText);
    }

    std::vector<int> seen(count, 0);
    for (const nlohmann::json& cell : cells) {
        Point point = readPoint(cell, world);
        int index = point.getY() * world.getWidth() + point.getX();
        if (seen[index]) {
            throw std::runtime_error(loadCellErrorText);
        }

        seen[index] = 1;
        readCell(cell, world.getCell(point));
    }
}

void SaveReader::readCell(const nlohmann::json& data, Cell& cell) const {
    int terrain = readInt(data, saveTerrainField, 0,
                          static_cast<int>(TerrainType::Swamp));
    int cost =
        readInt(data, saveMovementCostField, 0, maximumSavedMovementCost);
    readInt(data, saveOccupantField, 0, static_cast<int>(OccupantType::Robot));
    if (terrain == static_cast<int>(TerrainType::Wall) && cost != 0) {
        throw std::runtime_error(loadCellErrorText);
    }

    cell.setTerrainType(static_cast<TerrainType>(terrain));
    cell.setMovementCost(cost);
    if (readBool(data, saveSeenField)) {
        cell.markSeen();
    }

    const nlohmann::json& statuses =
        readArray(data, saveStatusesField, maximumCellStatuses);
    for (const nlohmann::json& item : statuses) {
        StatusConfig status = readStatusConfig(item);
        for (const StatusConfig& current : cell.statuses()) {
            if (current.stausType == status.stausType) {
                throw std::runtime_error(loadStatusErrorText);
            }
        }

        cell.addStatus(status);
    }
}

void SaveReader::validateCells(const nlohmann::json& data,
                               const World& world) const {
    for (const nlohmann::json& item : data.at(saveCellsField)) {
        const Cell& cell = world.getCell(readPoint(item, world));
        int occupant = readInt(item, saveOccupantField, 0,
                               static_cast<int>(OccupantType::Robot));
        if (occupant != static_cast<int>(cell.getOccupantType()) ||
            (cell.hasStatus() && !cell.isWalkable())) {
            throw std::runtime_error(loadCellErrorText);
        }
    }
}

void SaveReader::readEvents(const nlohmann::json& data, World& world) const {
    const nlohmann::json& events =
        readArray(data, saveEventsField, maximumSavedEffects);
    for (const nlohmann::json& item : events) {
        int type =
            readInt(item, saveTypeField, 0, static_cast<int>(EvnetType::Heal));
        GameEvent event;
        event.eventType = static_cast<EvnetType>(type);
        const nlohmann::json& point = item.at(savePointField);
        if (!point.is_null()) {
            event.point = readPoint(point, world);
        }

        world.pushEvent(event);
    }
}
