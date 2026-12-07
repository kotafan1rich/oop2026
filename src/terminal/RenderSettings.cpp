#include "terminal/Renderer.hpp"

void Renderer::setDefaultSettings() {
    RenderModeSettings settings;
    settings.objects = standardRenderObjects;
    settings_.assign(static_cast<int>(BacklightMode::Count_), settings);
    RenderModeSettings& enemies =
        settings_[static_cast<int>(BacklightMode::Enemies)];
    enemies.objects[static_cast<int>(RenderObject::Enemy)].foreground =
        Color::Red;
    enemies.objects[static_cast<int>(RenderObject::Friendly)].foreground =
        Color::Green;
    settings_[static_cast<int>(BacklightMode::WalkableCells)]
        .blockedBackground = Color::Yellow;
    settings_[static_cast<int>(BacklightMode::StatusCells)].statusBackground =
        Color::Blue;
}
