#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "view/WorldView.hpp"

const std::string levelProgressText = "STAGE ";
const std::string endlessLevelsText = "endless";

struct RenderIcons {
    char floor = ' ';
    char wall = '#';
    char swamp = '~';
    char player = '&';
    char enemy = '@';
    char friendly = 'H';
    char factory = '+';
    char deadRobot = '%';
    char unknown = '*';
};

struct RenderStatuses {
    static constexpr std::string_view slowdown = "\033[30;43m Slowdown \033[0m";
    static constexpr std::string_view overload = "\033[30;45m Overload \033[0m";
    static constexpr std::string_view burning = "\033[37;41m Burning \033[0m";
    static constexpr std::string_view shield = "\033[37;44m Shield \033[0m";
    static constexpr std::string_view attackBoost = "\033[30;42m Attack Boost \033[0m";
};

enum class Color {
    Default,
    Red,
    Green,
    Yellow,
    Blue,
};

enum class BacklightMode {
    Default,
    Enemies,
    WalkableCells,
    StatusCells,

    Count_,
};

struct RenderCell {
    char symbol = ' ';
    Color foreground = Color::Default;
    Color background = Color::Default;

    std::string withColor() const;
};

class Renderer {
   private:
    RenderIcons icons_;
    std::vector<RenderCell> cells_;
    std::string controlsHint_;
    std::string message_;

    bool isInsideCircle(int x, int y, int centerX, int centerY, int radius) const;
    std::string getLevelProgress(const WorldView& view) const;

   public:
    Renderer();
    ~Renderer();

    void setControlsHint(const std::string& hint);
    void setMessage(const std::string& message);

    const RenderIcons& getIcons() const;

    std::string renderWorld(const WorldView& view, BacklightMode mode);

    void highlightCircle(const WorldView& view, int centerX, int centerY,
                         int radius);
    void highlightPoint(const WorldView& view, int x, int y);

    void drawWorld(const WorldView& view, BacklightMode mode);
    void drawField(const WorldView& view, BacklightMode mode);
    void drawFactory(const WorldView& view);
    void drawRobots(const WorldView& view, BacklightMode mode);
    void drawPlayer(const WorldView& view, BacklightMode mode);

    RenderCell getTerrainRenderCell(BacklightMode mode, const CellView& cell);

    std::string getInterface(const WorldView& view, BacklightMode mode);
    std::string getStatusStat(const PlayerView& player);
    std::string getBacklightModes(BacklightMode mode);

    void setCell(int x, int y, int rowLength, RenderCell cell);

    char getTerrainSymbol(const CellView& cell) const;
    char getRobotSymbol(const RobotView& robot) const;
    char getFactorySymbol() const;

    Color getTerrainColor(BacklightMode mode, const CellView& cell) const;
    Color getRobotColor(BacklightMode mode, const RobotView& robot) const;

    std::string getStatusText(ViewStatus statusType);
    std::string getModeText(BacklightMode currentMode,
                            BacklightMode mode) const;
};
