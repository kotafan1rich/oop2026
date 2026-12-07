#pragma once

#include <fstream>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

#include "game/world/World.hpp"
#include "game/levels/LevelGeneratorState.hpp"

const std::string levelsFilePath = "config/levels.json";
const std::string fileLevelsField = "levels";
const std::string fileHeightField = "height";
const std::string fileWidthField = "width";
const std::string fileMapField = "map";
const std::string fileStatusesField = "statuses";
const std::string fileXField = "x";
const std::string fileYField = "y";
const std::string fileTypeField = "type";
const std::string fileTurnsField = "turns";
const std::string fileValueField = "value";
const std::string slowdownFileName = "Slowdown";
const std::string overloadFileName = "Overload";
const std::string burningFileName = "Burning";
const std::string shieldFileName = "Shield";
const std::string itemPickupFileName = "ItemPickup";
const std::string fileOpenErrorText = "Cannot open level file: ";
const std::string fileFormatErrorText = "Invalid level file format";
const std::string fileIntegerErrorText = "Invalid integer field: ";
const std::string fileRowErrorText = "Invalid map row width";
const std::string fileSymbolErrorText = "Unknown map symbol";
const std::string filePlayerErrorText =
    "Level must have exactly one player start";
const std::string fileStartErrorText = "Player start is blocked";
const std::string filePlacementErrorText =
    "Objects overlap or occupy blocked cells";
const std::string fileStatusErrorText = "Invalid cell status";
const std::string fileStatusCellErrorText =
    "Cell statuses overlap or exceed the limit";
const std::string fileLevelErrorText = "Requested level is missing from file";
constexpr int maximumFileLevels = 1000;
constexpr int maximumCellStatuses = 2;
constexpr int maximumFileStatusParameter = 1000;
constexpr char fileWallSymbol = '#';
constexpr char fileFloorSymbol = '.';
constexpr char fileSwampSymbol = '~';
constexpr char filePlayerSymbol = 'P';
constexpr char fileEnemyHealSymbol = 'E';
constexpr char fileEnemyTeleportSymbol = 'T';
constexpr char fileFriendlySymbol = 'H';
constexpr char fileFactorySymbol = 'F';

class FileLevelGenerator {
   private:
    std::string path_;

    int readInteger(const nlohmann::json& data, const std::string& field,
                    int minimum, int maximum) const;
    Point readLevels(const nlohmann::json& data, World& world, int level) const;
    Point readLevel(const nlohmann::json& data, World& world, int level) const;
    void readSize(const nlohmann::json& data, World& world) const;
    std::vector<std::string> readMap(const nlohmann::json& data,
                                     World& world) const;
    void setTerrain(Cell& cell, char symbol) const;
    Point findPlayer(const std::vector<std::string>& map) const;
    void createEntities(World& world, const std::vector<std::string>& map,
                        int level) const;
    void createRobot(World& world, const Point& point, char symbol,
                     int level) const;
    void createFactory(World& world, const Point& point, int level) const;
    RobotConfig getRobotConfig(int level) const;
    void readStatuses(const nlohmann::json& data, World& world) const;
    void readStatus(const nlohmann::json& data, World& world) const;
    StatusType getStatusType(const std::string& name) const;
    bool isValidStatus(const StatusConfig& status) const;
    bool isItemValue(int value) const;
    void addStatus(Cell& cell, const StatusConfig& status) const;

   public:
    explicit FileLevelGenerator(const std::string& path = levelsFilePath);
    Point generate(World& world, int level);
    LevelGeneratorState getState() const;
    void restoreState(const LevelGeneratorState& state);
};
