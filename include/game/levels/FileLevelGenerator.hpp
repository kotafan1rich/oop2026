#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "game/world/World.hpp"

const std::string levelsFilePath = "config/levels.txt";
const std::string levelsFileTag = "LEVELS";
const std::string levelFileTag = "LEVEL";
const std::string statusesFileTag = "STATUSES";
const std::string levelEndFileTag = "END";
const std::string slowdownFileName = "Slowdown";
const std::string overloadFileName = "Overload";
const std::string burningFileName = "Burning";
const std::string shieldFileName = "Shield";
const std::string itemPickupFileName = "ItemPickup";
const std::string fileOpenErrorText = "Cannot open level file: ";
const std::string fileFormatErrorText = "Invalid level file format";
const std::string fileSizeErrorText = "Invalid level dimensions";
const std::string fileRowErrorText = "Invalid map row width";
const std::string fileSymbolErrorText = "Unknown map symbol";
const std::string filePlayerErrorText = "Level must have exactly one player start";
const std::string fileStartErrorText = "Player start is blocked";
const std::string filePlacementErrorText = "Objects overlap or occupy blocked cells";
const std::string fileStatusErrorText = "Invalid cell status";
const std::string fileStatusCellErrorText = "Cell statuses overlap or exceed the limit";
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

    void expectTag(std::ifstream& file, const std::string& tag) const;
    int readCount(std::ifstream& file, int maximum) const;
    Point readLevel(std::ifstream& file, World& world, int level) const;
    void readSize(std::ifstream& file, World& world) const;
    std::vector<std::string> readMap(std::ifstream& file, World& world) const;
    void setTerrain(Cell& cell, char symbol) const;
    Point findPlayer(const std::vector<std::string>& map) const;
    void createEntities(World& world, const std::vector<std::string>& map,
                        int level) const;
    void createRobot(World& world, const Point& point, char symbol, int level) const;
    void createFactory(World& world, const Point& point, int level) const;
    RobotConfig getRobotConfig(int level) const;
    void readStatuses(std::ifstream& file, World& world) const;
    void readStatus(std::ifstream& file, World& world) const;
    StatusType getStatusType(const std::string& name) const;
    bool isValidStatus(const StatusConfig& status) const;
    bool isItemValue(int value) const;
    void addStatus(Cell& cell, const StatusConfig& status) const;

   public:
    explicit FileLevelGenerator(const std::string& path = levelsFilePath);
    Point generate(World& world, int level);
};
