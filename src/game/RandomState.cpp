#include "game/RandomState.hpp"

#include <sstream>
#include <stdexcept>

void validateRandomState(const std::string& state) {
    if (state.size() > maximumRandomStateLength) {
        throw std::invalid_argument(invalidRandomStateText);
    }

    std::istringstream input(state);
    bool nonzero = false;
    for (std::size_t i = 0; i < std::mt19937::state_size; i++) {
        unsigned long long value;
        if (!(input >> value) || value > std::mt19937::max()) {
            throw std::invalid_argument(invalidRandomStateText);
        }

        if ((i > 0 && value != 0) || value > std::mt19937::max() / 2) {
            nonzero = true;
        }
    }

    unsigned long long index;
    if (!(input >> index) || index > std::mt19937::state_size || !nonzero) {
        throw std::invalid_argument(invalidRandomStateText);
    }

    input >> std::ws;
    if (!input.eof()) {
        throw std::invalid_argument(invalidRandomStateText);
    }
}

std::mt19937 readRandomState(const std::string& state) {
    validateRandomState(state);
    std::istringstream input(state);
    std::mt19937 generator;
    input >> generator;
    return generator;
}
