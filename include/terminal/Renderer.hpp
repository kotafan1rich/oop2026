#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "view/WorldView.hpp"

const std::string levelProgressText = "STAGE ";
const std::string endlessLevelsText = "endless";
const std::string visualizationLoadErrorText =
    "Ошибка визуализации: стандартные настройки";

enum class Color {
    Default,
    Red,
    Green,
    Yellow,
    Blue,
    Black,
    Magenta,
    Cyan,
    White,
};

constexpr Color abilityRadiusBackground = Color::Red;
constexpr Color abilityTargetBackground = Color::Yellow;

const std::vector<std::string> foregroundColorCodes{
    "",         "\033[31m", "\033[32m", "\033[33m", "\033[34m",
    "\033[30m", "\033[35m", "\033[36m", "\033[37m"};
const std::vector<std::string> backgroundColorCodes{
    "",         "\033[41m", "\033[42m", "\033[43m", "\033[44m",
    "\033[40m", "\033[45m", "\033[46m", "\033[47m"};
const std::string resetColorCode = "\033[0m";

enum class BacklightMode {
    Default,
    Enemies,
    WalkableCells,
    StatusCells,

    Count_,
};

enum class RenderObject {
    Floor,
    Wall,
    Swamp,
    Player,
    Enemy,
    Friendly,
    Factory,
    DeadRobot,
    Unknown,
    Unseen,

    Count_,
};

struct RenderStatuses {
    static constexpr std::string_view slowdown = "\033[30;43m Slowdown \033[0m";
    static constexpr std::string_view overload = "\033[30;45m Overload \033[0m";
    static constexpr std::string_view burning = "\033[37;41m Burning \033[0m";
    static constexpr std::string_view shield = "\033[37;44m Shield \033[0m";
    static constexpr std::string_view attackBoost =
        "\033[30;42m Attack Boost \033[0m";
};

struct RenderCell {
    char symbol = ' ';
    Color foreground = Color::Default;
    Color background = Color::Default;

    std::string withColor() const;
};

const std::vector<RenderCell> standardRenderObjects{
    {' ', Color::Default, Color::Default},
    {'#', Color::Default, Color::Default},
    {'~', Color::Default, Color::Default},
    {'&', Color::Green, Color::Default},
    {'@', Color::Default, Color::Default},
    {'H', Color::Default, Color::Default},
    {'+', Color::Default, Color::Default},
    {'%', Color::Default, Color::Default},
    {'*', Color::Default, Color::Default},
    {' ', Color::Default, Color::Default},
};

struct RenderModeSettings {
    std::vector<RenderCell> objects;
    Color blockedBackground = Color::Default;
    Color statusBackground = Color::Default;
};

class Renderer {
   private:
    std::vector<RenderModeSettings> settings_;
    std::vector<RenderCell> cells_;
    std::string controlsHint_;
    std::string message_;

    bool isInsideCircle(int x, int y, int centerX, int centerY,
                        int radius) const;
    std::string getLevelProgress(const WorldView& view) const;
    RenderCell getObjectStyle(BacklightMode mode, RenderObject object) const;
    RenderObject getTerrainObject(const CellView& cell) const;
    RenderObject getRobotObject(const RobotView& robot) const;
    RenderCell getEntityCell(BacklightMode mode, RenderObject object,
                             const CellView& cell) const;

   protected:
    void setDefaultSettings();
    void setSettings(std::vector<RenderModeSettings> settings);

   public:
    Renderer();
    ~Renderer();

    void setControlsHint(const std::string& hint);
    void setMessage(const std::string& message);

    bool loadSettings();

    std::string renderWorld(const WorldView& view, BacklightMode mode);

    void highlightCircle(const WorldView& view, int centerX, int centerY,
                         int radius);
    void highlightPoint(const WorldView& view, int x, int y);

    void drawWorld(const WorldView& view, BacklightMode mode);
    void drawField(const WorldView& view, BacklightMode mode);
    void drawFactory(const WorldView& view, BacklightMode mode);
    void drawRobots(const WorldView& view, BacklightMode mode);
    void drawPlayer(const WorldView& view, BacklightMode mode);

    RenderCell getTerrainRenderCell(BacklightMode mode, const CellView& cell);

    std::string getInterface(const WorldView& view, BacklightMode mode);
    std::string getStatusStat(const PlayerView& player);
    std::string getBacklightModes(BacklightMode mode);

    void setCell(int x, int y, int rowLength, RenderCell cell);

    Color getTerrainColor(BacklightMode mode, const CellView& cell) const;

    std::string getStatusText(ViewStatus statusType);
    std::string getModeText(BacklightMode currentMode,
                            BacklightMode mode) const;
};
