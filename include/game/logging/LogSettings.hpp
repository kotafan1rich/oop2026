#pragma once

#include <string>

const std::string logConfigPath = "config/logging.json";
const std::string programInfoField = "program_info";
const std::string gameInfoField = "game_info";
const std::string programErrorField = "program_error";
const std::string gameErrorField = "game_error";
const std::string logConfigErrorText = "Ошибка настроек логирования: запись отключена";

enum class LogCategory {
    ProgramInfo,
    GameInfo,
    ProgramError,
    GameError,
};

struct LogSettings {
    bool programInfo = false;
    bool gameInfo = false;
    bool programError = false;
    bool gameError = false;

    bool load();
    bool isEnabled(LogCategory category) const;
};
