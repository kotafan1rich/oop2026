cmake_minimum_required(VERSION 3.20)

project(oop2026)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json CONFIG REQUIRED)

add_executable(game
    src/main.cpp
    src/game/Application.cpp
    src/game/logging/LogSettings.cpp
    src/game/RandomState.cpp
    src/game/save/SaveReader.cpp
    src/game/save/SaveReaderUnits.cpp
    src/game/save/SaveReaderEffects.cpp
    src/game/save/SaveWriter.cpp

    src/game/levels/PresetLevelGenerator.cpp
    src/game/levels/FileLevelGenerator.cpp
    src/game/levels/RandomLevelGenerator.cpp
    src/game/levels/CellStatusGenerator.cpp
    src/game/view/WorldViewBuilder.cpp
    src/game/items/Item.cpp
    src/game/items/HealthItem.cpp
    src/game/items/EnergyItem.cpp
    src/game/items/AttackItem.cpp
    src/game/abilities/Heal.cpp
    src/game/abilities/RangedAttack.cpp
    src/game/abilities/Splash.cpp
    src/game/abilities/Teleport.cpp
    src/game/navigation/PathFinder.cpp
    src/game/statuses/AttackBoost.cpp
    src/game/statuses/Burning.cpp
    src/game/statuses/ItemPickup.cpp
    src/game/statuses/Overload.cpp
    src/game/statuses/Shield.cpp
    src/game/statuses/Slowdown.cpp
    src/game/units/Player.cpp
    src/game/units/Robot.cpp
    src/game/world/Cell.cpp
    src/game/world/Factory.cpp
    src/game/world/Point.cpp
    src/game/world/World.cpp
    src/game/menu/AbilityMenu.cpp
    src/game/menu/MainMenu.cpp

    src/terminal/Input.cpp
    src/terminal/Renderer.cpp
    src/terminal/RenderSettings.cpp
    src/terminal/FileRenderer.cpp
    src/terminal/Terminal.cpp
)

target_include_directories(game PRIVATE include include/game/statuses)
target_link_libraries(game PRIVATE nlohmann_json::nlohmann_json)
