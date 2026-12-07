#include "terminal/Renderer.hpp"

#include <string>

Renderer::Renderer() {
    setDefaultSettings();
}

Renderer::~Renderer() {
}

bool Renderer::loadSettings() {
    return true;
}

void Renderer::setSettings(std::vector<RenderModeSettings> settings) {
    settings_ = std::move(settings);
}

RenderCell Renderer::getObjectStyle(BacklightMode mode,
                                    RenderObject object) const {
    return settings_[static_cast<int>(mode)].objects[static_cast<int>(object)];
}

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
    drawFactory(view, mode);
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
            if (isEdge) {
                cells_[y * view.width + x].background = abilityRadiusBackground;
            }
        }
    }
}

void Renderer::highlightPoint(const WorldView& view, int x, int y) {
    if (x >= 0 && x < view.width && y >= 0 && y < view.height) {
        cells_[y * view.width + x].background = abilityTargetBackground;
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

void Renderer::drawFactory(const WorldView& view, BacklightMode mode) {
    for (int y = 0; y < view.height; y++) {
        for (int x = 0; x < view.width; x++) {
            int index = y * view.width + x;
            const CellView& cell = view.cells[index];
            if (cell.factory && cell.seen) {
                cells_[index] =
                    getEntityCell(mode, RenderObject::Factory, cell);
            }
        }
    }
}

void Renderer::drawRobots(const WorldView& view, BacklightMode mode) {
    for (const RobotView& robot : view.robots) {
        const CellView& cell = view.cells[robot.y * view.width + robot.x];
        RenderCell renderCell =
            getEntityCell(mode, getRobotObject(robot), cell);
        setCell(robot.x, robot.y, view.width, renderCell);
    }
}

void Renderer::drawPlayer(const WorldView& view, BacklightMode mode) {
    const PlayerView& player = view.player;
    const CellView& cell = view.cells[player.y * view.width + player.x];
    RenderObject object =
        player.dead ? RenderObject::DeadRobot : RenderObject::Player;
    RenderCell renderCell = getEntityCell(mode, object, cell);
    setCell(player.x, player.y, view.width, renderCell);
}

RenderCell Renderer::getTerrainRenderCell(BacklightMode mode,
                                          const CellView& cell) {
    RenderCell renderCell = getObjectStyle(mode, getTerrainObject(cell));
    Color background = getTerrainColor(mode, cell);

    if (background != Color::Default) {
        renderCell.background = background;
    }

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
        if (!buffer.empty() && buffer.back() == '\n') {
            buffer.pop_back();
        }

        buffer += "  " + message_ + "\n";
    }

    return buffer;
}

void Renderer::setControlsHint(const std::string& hint) {
    controlsHint_ = hint;
}

void Renderer::setMessage(const std::string& message) {
    message_ = message;
}

std::string Renderer::getLevelProgress(const WorldView& view) const {
    std::string count = endlessLevelsText;
    if (view.levelCount > 0) {
        count = std::to_string(view.levelCount);
    }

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

RenderObject Renderer::getTerrainObject(const CellView& cell) const {
    if (!cell.seen) {
        return RenderObject::Unseen;
    }

    switch (cell.terrain) {
        case ViewTerrain::Floor:
            if (cell.visible) {
                return RenderObject::Floor;
            }

            return RenderObject::Unknown;
        case ViewTerrain::Wall:
            return RenderObject::Wall;
        case ViewTerrain::Swamp:
            return RenderObject::Swamp;
    }

    return RenderObject::Unknown;
}

Color Renderer::getTerrainColor(BacklightMode mode,
                                const CellView& cell) const {
    const RenderModeSettings& settings = settings_[static_cast<int>(mode)];
    if (!cell.walkable && cell.seen) {
        return settings.blockedBackground;
    }

    if (cell.hasStatus && cell.visible) {
        return settings.statusBackground;
    }

    return Color::Default;
}

RenderObject Renderer::getRobotObject(const RobotView& robot) const {
    if (robot.dead) {
        return RenderObject::DeadRobot;
    }

    if (robot.friendly) {
        return RenderObject::Friendly;
    }

    return RenderObject::Enemy;
}

RenderCell Renderer::getEntityCell(BacklightMode mode, RenderObject object,
                                   const CellView& cell) const {
    RenderCell result = getObjectStyle(mode, object);
    if (result.background == Color::Default) {
        result.background = getTerrainColor(mode, cell);
    }

    return result;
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
    std::string result = foregroundColorCodes[static_cast<int>(foreground)];
    result += backgroundColorCodes[static_cast<int>(background)];
    result += symbol;
    if (foreground != Color::Default || background != Color::Default) {
        result += resetColorCode;
    }

    return result;
}
