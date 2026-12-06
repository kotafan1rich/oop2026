#pragma once

#include "game/levels/LevelGeneratorState.hpp"

struct SaveInfo {
    int levelNumber = 1;
    int levelCount = 1;
    int height = 0;
    int width = 0;
    int backlightMode = 0;
    LevelGeneratorState generator;
};
