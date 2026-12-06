#pragma once

#include <random>
#include <string>

const std::string invalidRandomStateText = "Invalid random generator state";
constexpr int maximumRandomStateLength = 10000;

std::mt19937 readRandomState(const std::string& state);
