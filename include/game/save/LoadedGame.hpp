#pragma once

#include <memory>

#include "game/save/SaveInfo.hpp"
#include "game/world/World.hpp"

struct LoadedGame {
    SaveInfo info;
    std::unique_ptr<World> world;
};
