#include "game/levels/CellStatusGenerator.hpp"
#include "game/RandomState.hpp"

#include <algorithm>
#include <array>
#include <sstream>

#include "game/statuses/Burning.hpp"
#include "game/statuses/Slowdown.hpp"

CellStatusGenerator::CellStatusGenerator()
    : generator_(std::random_device{}()) {
}

std::string CellStatusGenerator::getRandomState() const {
    std::ostringstream state;
    state << generator_;
    return state.str();
}

void CellStatusGenerator::setRandomState(const std::string& state) {
    generator_ = readRandomState(state);
}

std::vector<Point> CellStatusGenerator::getWalkableCells(
    const World& world) const {
    std::vector<Point> cells;
    for (int y = 0; y < world.getHeight(); y++) {
        for (int x = 0; x < world.getWidth(); x++) {
            Point point(x, y);
            if (world.getCell(point).isWalkable()) {
                cells.push_back(point);
            }
        }
    }

    return cells;
}

void CellStatusGenerator::generate(World& world, int level) {
    std::vector<Point> cells = getWalkableCells(world);
    std::shuffle(cells.begin(), cells.end(), generator_);
    int count = world.getWidth() * world.getHeight() *
                initialStatusCellPercent / percentageBase;
    count += (level - 1) * statusCellsPerLevel;
    count = std::min(count, static_cast<int>(cells.size()));
    for (int i = 0; i < count; i++) {
        fillCell(world.getCell(cells[i]));
    }
}

void CellStatusGenerator::fillCell(Cell& cell) {
    std::discrete_distribution<int> statusCount(
        {oneCellStatusWeight, twoCellStatusesWeight});
    int count = statusCount(generator_) + 1;
    std::uniform_int_distribution<std::size_t> itemChoice(
        0, availableItemTypes.size() - 1);
    std::array<StatusConfig, 5> statuses = {{
        {StatusType::Slowdown, defaultSlowdownDuration, 0},
        {StatusType::Overload, 0, 0},
        {StatusType::Burning, cellBurningDuration, defaultBurningDamage},
        {StatusType::Shield, 0, cellShieldAmount},
        {StatusType::ItemPickup, 0,
         static_cast<int>(availableItemTypes[itemChoice(generator_)])},
    }};
    std::shuffle(statuses.begin(), statuses.end(), generator_);
    for (int i = 0; i < count; i++) {
        cell.addStatus(statuses[i]);
    }
}
