#pragma once

#include <string>

const std::string presetModeName = "preset";
const std::string randomModeName = "random";
const std::string endlessModeName = "endless";
const std::string fileModeName = "file";

struct LevelGeneratorState {
    std::string mode;
    std::string filePath;
    std::string randomState;
    std::string statusRandomState;
};
