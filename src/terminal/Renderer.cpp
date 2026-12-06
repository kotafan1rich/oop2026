#include "terminal/Renderer.hpp"

#include <string>

Renderer::Renderer() {}

Renderer::~Renderer() {}

const RenderIcons& Renderer::getIcons() const { return icons_; }

std::string Renderer::renderWorld(const WorldView& view, BacklightMode mode) {
    std::string buffer;
    for (int y = 0; y < view.height; y++) {
        for (int x = 0; x < view.width; x++) {
            buffer += cells_[y * view.width + x].withColor();
        }
        buffer += "\n";
    }
    buffer += getInterface(view, mode);
    return buffer;
}

void Renderer::drawWorld(const WorldView& view, BacklightMode mode) {
    drawField(view, mode);
    drawFactory(view);
    drawRobots(view, mode);
    drawPlayer(view, mode);
}

bool Renderer::isInsideCircle(int x, int y, int centerX, int centerY,
                              int radius) const {
    int dx = x - centerX;
    int dy = y - centerY;
    return dx * dx + dy * dy <= radius * radius;
}

void Renderer::highlightCircle(const WorldView& view, int centerX, int centerY,
                               int radius) {
    for (int y = 0; y < view.height; y++) {
        for (int x = 0; x < view.width; x++) {
            bool isEdge =
                isInsideCircle(x, y, centerX, centerY, radius) &&
                (!isInsideCircle(x - 1, y, centerX, centerY, radius) ||
                 !isInsideCircle(x + 1, y, centerX, centerY, radius) ||
                 !isInsideCircle(x, y - 1, centerX, centerY, radius) ||
                 !isInsideCircle(x, y + 1, centerX, centerY, radius));
            if (isEdge) cells_[y * view.width + x].background = Color::Red;
        }
    }
}

void Renderer::highlightPoint(const WorldView& view, int x, int y) {
    if (x >= 0 && x < view.width && y >= 0 && y < view.height) {
        cells_[y * view.width + x].background = Color::Yellow;
    }
}

void Renderer::drawField(const WorldView& view, BacklightMode mode) {
    cells_.resize(view.height * view.width);
    for (int y = 0; y < view.height; y++) {
        for (int x = 0; x < view.width; x++) {
            const CellView& cell = view.cells[y * view.width + x];
            setCell(x, y, view.width, getTerrainRenderCell(mode, cell));
        }
    }
}

void Renderer::drawFactory(const WorldView& view) {
    for (int y = 0; y < view.height; y++) {
        for (int x = 0; x < view.width; x++) {
            int index = y * view.width + x;
            const CellView& cell = view.cells[index];
            if (cell.factory && cell.seen) {
                cells_[index].symbol = getFactorySymbol();
            }
        }
    }
}

void Renderer::drawRobots(const WorldView& view, BacklightMode mode) {
    for (const RobotView& robot : view.robots) {
        const CellView& cell = view.cells[robot.y * view.width + robot.x];
        RenderCell renderCell;
        renderCell.symbol = getRobotSymbol(robot);
        renderCell.foreground = getRobotColor(mode, robot);
        renderCell.background = getTerrainColor(mode, cell);
        setCell(robot.x, robot.y, view.width, renderCell);
    }
}

void Renderer::drawPlayer(const WorldView& view, BacklightMode mode) {
    const PlayerView& player = view.player;
    const CellView& cell = view.cells[player.y * view.width + player.x];
    RenderCell renderCell;
    renderCell.symbol = icons_.player;
    renderCell.foreground = Color::Green;
    renderCell.background = getTerrainColor(mode, cell);
    if (player.dead) renderCell.symbol = icons_.deadRobot;
    setCell(player.x, player.y, view.width, renderCell);
}

RenderCell Renderer::getTerrainRenderCell(BacklightMode mode,
                                          const CellView& cell) {
    RenderCell renderCell;
    renderCell.symbol = getTerrainSymbol(cell);
    renderCell.background = getTerrainColor(mode, cell);
    return renderCell;
}

std::string Renderer::getInterface(const WorldView& view, BacklightMode mode) {
    const PlayerView& player = view.player;

    std::string buffer = getLevelProgress(view) + getStatusStat(player) + "\n";

    buffer += getBacklightModes(mode) + "\n";

    buffer += "Health: " + std::to_string(player.health) + "/" +
              std::to_string(player.maxHealth);

    buffer += "  Energy: " + std::to_string(player.energy) + "/" +
              std::to_string(player.maxEnergy) + "\n";

    buffer += "LEVEL " + std::to_string(player.level) + " - " +
              std::to_string(player.experience) + "/" +
              std::to_string(player.experienceToNextLevel) + "  ";

    buffer += "Items: Health " + std::to_string(player.healthItems) +
              "  Energy " + std::to_string(player.energyItems) + "  Attack " +
              std::to_string(player.attackItems) + "\n";
    buffer += controlsHint_;
    if (!message_.empty()) {
        if (!buffer.empty() && buffer.back() == '\n') buffer.pop_back();
        buffer += "  " + message_ + "\n";
    }

    return buffer;
}

void Renderer::setControlsHint(const std::string& hint) {
    controlsHint_ = hint;
}

void Renderer::setMessage(const std::string& message) { message_ = message; }

std::string Renderer::getLevelProgress(const WorldView& view) const {
    std::string count = endlessLevelsText;
    if (view.levelCount > 0) count = std::to_string(view.levelCount);
    return levelProgressText + std::to_string(view.levelNumber) + "/" + count;
}

std::string Renderer::getStatusStat(const PlayerView& player) {
    std::string buffer = "";
    for (ViewStatus status : player.statuses) {
        buffer += " " + getStatusText(status);
    }

    return buffer;
}

std::string Renderer::getBacklightModes(BacklightMode mode) {
    const int count = static_cast<int>(BacklightMode::Count_);
    std::string buffer = "";
    for (int i = 0; i < count; i++) {
        BacklightMode currentMode = static_cast<BacklightMode>(i);
        buffer += " " + getModeText(mode, currentMode);
    }

    return buffer;
}

void Renderer::setCell(int x, int y, int rowLength, RenderCell cell) {
    int index = y * rowLength + x;
    if (x >= 0 && x < rowLength && y >= 0 &&
        index < static_cast<int>(cells_.size())) {
        cells_[index] = cell;
    }
}

char Renderer::getTerrainSymbol(const CellView& cell) const {
    if (!cell.seen) return icons_.floor;
    switch (cell.terrain) {
        case ViewTerrain::Floor:
            if (cell.visible) return icons_.floor;
            return icons_.unknown;
        case ViewTerrain::Wall:
            return icons_.wall;
        case ViewTerrain::Swamp:
            return icons_.swamp;
    }
    return icons_.unknown;
}

Color Renderer::getTerrainColor(BacklightMode mode,
                                const CellView& cell) const {
    switch (mode) {
        case BacklightMode::WalkableCells:
            if (!cell.walkable && cell.seen) return Color::Yellow;
            break;
        case BacklightMode::StatusCells:
            if (cell.hasStatus && cell.visible) return Color::Blue;
            break;
        default:
            break;
    }
    return Color::Default;
}

char Renderer::getRobotSymbol(const RobotView& robot) const {
    if (robot.dead) return icons_.deadRobot;
    if (robot.friendly) return icons_.friendly;
    return icons_.enemy;
}

Color Renderer::getRobotColor(BacklightMode mode,
                              const RobotView& robot) const {
    if (mode == BacklightMode::Enemies) {
        if (robot.sameTeam) return Color::Green;
        return Color::Red;
    }
    return Color::Default;
}

char Renderer::getFactorySymbol() const {
    RenderIcons icons = getIcons();
    return icons.factory;
}

std::string Renderer::getStatusText(ViewStatus statusType) {
    switch (statusType) {
        case ViewStatus::Slowdown:
            return std::string(RenderStatuses::slowdown);
        case ViewStatus::Overload:
            return std::string(RenderStatuses::overload);
        case ViewStatus::Burning:
            return std::string(RenderStatuses::burning);
        case ViewStatus::Shield:
            return std::string(RenderStatuses::shield);
        case ViewStatus::AttackBoost:
            return std::string(RenderStatuses::attackBoost);
    }
    return {};
}

std::string Renderer::getModeText(BacklightMode selectedMode,
                                  BacklightMode mode) const {
    std::string text;
    switch (mode) {
        case BacklightMode::Default:
            text += "Обычный";
            break;
        case ::BacklightMode::Enemies:
            text += "Враги";
            break;
        case ::BacklightMode::StatusCells:
            text += "Статусы";
            break;
        case ::BacklightMode::WalkableCells:
            text += "Непроходимые";
            break;

        default:
            break;
    }
    if (mode == selectedMode) {
        text = "\033[44m" + text + "\033[0m";
    }

    return text;
}

std::string RenderCell::withColor() const {
    std::string result;

    switch (foreground) {
        case Color::Red:
            result += "\033[31m";
            break;
        case Color::Green:
            result += "\033[32m";
            break;
        case Color::Yellow:
            result += "\033[33m";
            break;
        case Color::Blue:
            result += "\033[34m";
            break;
        case Color::Default:
            break;
    }

    switch (background) {
        case Color::Red:
            result += "\033[41m";
            break;
        case Color::Green:
            result += "\033[42m";
            break;
        case Color::Yellow:
            result += "\033[43m";
            break;
        case Color::Blue:
            result += "\033[44m";
            break;
        case Color::Default:
            break;
    }

    result += symbol;

    if (foreground != Color::Default || background != Color::Default) {
        result += "\033[0m";
    }

    return result;
}
