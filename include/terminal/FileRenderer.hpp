#pragma once

#include <nlohmann/json.hpp>

#include "terminal/Renderer.hpp"

const std::string visualizationConfigPath = "config/visualization.json";
const std::string visualizationFormatErrorText =
    "Invalid visualization settings";
const std::string renderModesField = "modes";
const std::string renderObjectsField = "objects";
const std::string renderSymbolField = "symbol";
const std::string renderForegroundField = "foreground";
const std::string renderBackgroundField = "background";
const std::string blockedBackgroundField = "blocked_background";
const std::string statusBackgroundField = "status_background";
const std::vector<std::string> renderModeNames{"Default", "Enemies",
                                               "WalkableCells", "StatusCells"};
const std::vector<std::string> renderObjectNames{
    "floor",    "wall",    "swamp",      "player",  "enemy",
    "friendly", "factory", "dead_robot", "unknown", "unseen"};
const std::vector<std::string> renderColorNames{"default", "red",  "green",
                                                "yellow",  "blue", "black",
                                                "magenta", "cyan", "white"};
constexpr int firstRenderSymbol = 32;
constexpr int lastRenderSymbol = 126;

class FileRenderer : public Renderer {
   private:
    Color readColor(const nlohmann::json& data, const std::string& field) const;
    RenderCell readCell(const nlohmann::json& data) const;
    RenderModeSettings readMode(const nlohmann::json& data) const;

   public:
    bool loadSettings();
};
