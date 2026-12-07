#pragma once

#include <limits>
#include <memory>
#include <string>
#include <nlohmann/json.hpp>

#include "game/save/LoadedGame.hpp"
#include "game/save/SaveFormat.hpp"

constexpr int maximumSavedNumber = std::numeric_limits<int>::max() / 4;
constexpr int maximumSavedMovementCost =
    maximumSavedNumber / (maxHeight * maxWidth);
constexpr int maximumSavedLevel = 1000000;
constexpr int maximumSavedItems = 1000000;
constexpr int maximumSavedEffects = 100000;
constexpr int maximumSavedRadius = 10000;
constexpr int maximumSavedVisibility = maxHeight + maxWidth;
const std::string loadOpenErrorText = "Cannot open save file: ";
const std::string loadFormatErrorText = "Invalid save format: ";
const std::string loadValueErrorText = "Invalid saved value: ";
const std::string loadPlacementErrorText = "Invalid saved object placement";
const std::string loadCellErrorText = "Invalid saved cells or occupancy";
const std::string loadAbilityErrorText = "Invalid saved ability";
const std::string loadStatusErrorText = "Invalid saved status";
const std::string loadModeErrorText = "Invalid saved game mode or level";

class SaveReader {
   private:
    int readInt(const nlohmann::json& data, const std::string& field,
                int minimum, int maximum) const;
    bool readBool(const nlohmann::json& data, const std::string& field) const;
    std::string readString(const nlohmann::json& data,
                           const std::string& field) const;
    const nlohmann::json& readArray(const nlohmann::json& data,
                                    const std::string& field,
                                    int maximum) const;
    SaveInfo readInfo(const nlohmann::json& data) const;
    void validateInfo(const SaveInfo& info) const;
    void validateGenerator(const SaveInfo& info) const;
    std::unique_ptr<World> readWorld(const nlohmann::json& data) const;
    void readCells(const nlohmann::json& data, World& world) const;
    void readCell(const nlohmann::json& data, Cell& cell) const;
    void validateCells(const nlohmann::json& data, const World& world) const;
    Point readPoint(const nlohmann::json& data, const World& world) const;
    void readPlayer(const nlohmann::json& data, World& world) const;
    void readRobots(const nlohmann::json& data, World& world) const;
    void readRobot(const nlohmann::json& data, Robot& robot,
                   const World& world) const;
    void readRobotStats(const nlohmann::json& data, Robot& robot) const;
    void readItems(const nlohmann::json& data, Player& player) const;
    void readFactories(const nlohmann::json& data, World& world) const;
    void readFactory(const nlohmann::json& data, World& world) const;
    RobotConfig readRobotConfig(const nlohmann::json& data) const;
    void readEvents(const nlohmann::json& data, World& world) const;
    void readAbilities(const nlohmann::json& data, Robot& robot) const;
    AbilityState readAbilityState(const nlohmann::json& data) const;
    bool isValidAbility(const AbilityState& state) const;
    std::unique_ptr<Ability> makeAbility(const AbilityState& state) const;
    StatusConfig readStatusConfig(const nlohmann::json& data) const;
    StatusState readStatusState(const nlohmann::json& data) const;
    bool isValidStatus(const StatusState& state) const;
    bool isValidItem(int value) const;
    void validateStatusTotals(const Robot& robot) const;
    void addStatusTotals(const std::vector<std::unique_ptr<Status>>& statuses,
                         std::vector<long long>& totals) const;
    std::unique_ptr<Status> makeStatus(const StatusState& state) const;
    void readStatuses(const nlohmann::json& data, Robot& robot,
                      const std::string& field, bool pending) const;

   public:
    std::unique_ptr<LoadedGame> load(
        const std::string& path = saveFilePath) const;
};
