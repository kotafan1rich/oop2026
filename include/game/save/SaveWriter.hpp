#pragma once

#include <string>
#include <nlohmann/json.hpp>

#include "game/save/SaveFormat.hpp"
#include "game/save/SaveInfo.hpp"
#include "game/world/World.hpp"

class SaveWriter {
   private:
    void writeFile(const std::string& path, const World& world,
                   const SaveInfo& info) const;
    nlohmann::json makeGame(const SaveInfo& info) const;
    nlohmann::json makeWorld(const World& world) const;
    nlohmann::json makeCells(const World& world) const;
    nlohmann::json makeCell(const Cell& cell, int x, int y) const;
    nlohmann::json makePlayer(const Player& player) const;
    nlohmann::json makeRobot(const Robot& robot) const;
    nlohmann::json makeRobots(const World& world) const;
    nlohmann::json makeAbility(const Ability& ability) const;
    nlohmann::json makeStatusConfig(const StatusConfig& status) const;
    nlohmann::json makeStatuses(
        const std::vector<std::unique_ptr<Status>>& statuses) const;
    nlohmann::json makeItems(const Player& player) const;
    nlohmann::json makeFactories(const World& world) const;
    nlohmann::json makeFactory(const Factory& factory) const;
    nlohmann::json makeRobotConfig(const RobotConfig& config) const;
    nlohmann::json makeEvents(const World& world) const;
    nlohmann::json makeEvent(const GameEvent& event) const;

   public:
    void save(const std::string& path, const World& world,
              const SaveInfo& info) const;
};
