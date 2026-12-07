#include "game/logging/LogSettings.hpp"

#include <fstream>
#include <nlohmann/json.hpp>

bool LogSettings::load() {
    *this = LogSettings{};
    try {
        std::ifstream file(logConfigPath);
        if (!file.is_open()) {
            return false;
        }

        nlohmann::json data = nlohmann::json::parse(file);
        if (file.bad() || !data.at(programInfoField).is_boolean() ||
            !data.at(gameInfoField).is_boolean() ||
            !data.at(programErrorField).is_boolean() ||
            !data.at(gameErrorField).is_boolean()) {
            return false;
        }

        programInfo = data.at(programInfoField).get<bool>();
        gameInfo = data.at(gameInfoField).get<bool>();
        programError = data.at(programErrorField).get<bool>();
        gameError = data.at(gameErrorField).get<bool>();
        return true;
    } catch (const nlohmann::json::exception&) {
        return false;
    }
}

bool LogSettings::isEnabled(LogLevel category) const {
    switch (category) {
        case LogLevel::ProgramInfo:
            return programInfo;
        case LogLevel::GameInfo:
            return gameInfo;
        case LogLevel::ProgramError:
            return programError;
        case LogLevel::GameError:
            return gameError;
    }

    return false;
}
