#include <exception>
#include <iostream>

#include "game/Application.hpp"

int main() {
    try {
        Application application;
        application.run();
        return 0;
    } catch (const std::exception& error) {
        std::cout << "Fatal error: " << error.what() << '\n';
        return 1;
    }
}
