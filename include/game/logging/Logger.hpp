#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "game/logging/LogSettings.hpp"

constexpr bool separateLogFiles = false;
const std::string commonLogPath = "game.log";
const std::string informationLogPath = "info.log";
const std::string errorsLogPath = "errors.log";
const std::vector<std::string> logCategoryNames{"PROGRAM_INFO", "GAME_INFO",
                                                "PROGRAM_ERROR", "GAME_ERROR"};
const std::string programStartedLog = "Program started";
const std::string programExitedLog = "Program exited";
const std::string mainMenuLog = "Main menu";
const std::string newGameLog = "New game: ";
const std::string saveSuccessLog = "Game saved";
const std::string saveFailureLog = "Save failed: ";
const std::string loadAttemptLog = "Loading game";
const std::string loadSuccessLog = "Game loaded";
const std::string loadFailureLog = "Load failed: ";
const std::string programFailureLog = "Operation failed: ";
const std::string controlsFailureLog = "Invalid controls configuration";
const std::string visualizationFailureLog =
    "Invalid visualization configuration";
const std::string turnFinishedLog = "Turn finished";
const std::string levelCreatedLog = "Level created: ";
const std::string gameWonLog = "Game completed";
const std::string gameLostLog = "Player defeated";
const std::string movementLog = "Movement action: ";
const std::string movementFailureLog = "Blocked movement to: ";
const std::string targetFailureLog = "Target outside field or ability radius: ";
const std::string abilityUsedLog = "Ability command accepted: ";
const std::string abilityFailureLog = "Ability cannot be used: ";
const std::string abilityAddedLog = "Ability added: ";
const std::string abilityUpgradedLog = "Ability upgraded: ";
const std::string rankIncreasedLog = "Player rank increased: ";

template <bool SeparateFiles = separateLogFiles>
class Logger {
   private:
    LogSettings settings_;

    std::string getPath(LogLevel category) const {
        if (!SeparateFiles) {
            return commonLogPath;
        }

        if (category == LogLevel::ProgramError ||
            category == LogLevel::GameError) {
            return errorsLogPath;
        }

        return informationLogPath;
    }

   public:
    bool loadSettings() {
        return settings_.load();
    }

    void write(LogLevel category, const std::string& message) const {
        if (!settings_.isEnabled(category)) {
            return;
        }

        std::ofstream file(getPath(category), std::ios::app);
        if (!file.is_open()) {
            return;
        }

        file << '[' << logCategoryNames[static_cast<int>(category)] << "] "
             << message << '\n';
    }
};
