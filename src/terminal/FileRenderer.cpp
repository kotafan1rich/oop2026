#include "terminal/FileRenderer.hpp"

#include <fstream>
#include <stdexcept>

Color FileRenderer::readColor(const nlohmann::json& data,
                              const std::string& field) const {
    const nlohmann::json& color = data.at(field);
    if (!color.is_string()) {
        throw std::runtime_error(visualizationFormatErrorText);
    }

    for (std::size_t i = 0; i < renderColorNames.size(); i++) {
        if (color.get<std::string>() == renderColorNames[i]) {
            return static_cast<Color>(i);
        }
    }

    throw std::runtime_error(visualizationFormatErrorText);
}

RenderCell FileRenderer::readCell(const nlohmann::json& data) const {
    const nlohmann::json& symbol = data.at(renderSymbolField);
    if (!symbol.is_string()) {
        throw std::runtime_error(visualizationFormatErrorText);
    }

    std::string text = symbol.get<std::string>();
    if (text.size() != 1 || text[0] < firstRenderSymbol ||
        text[0] > lastRenderSymbol) {
        throw std::runtime_error(visualizationFormatErrorText);
    }

    RenderCell cell;
    cell.symbol = text[0];
    cell.foreground = readColor(data, renderForegroundField);
    cell.background = readColor(data, renderBackgroundField);
    return cell;
}

RenderModeSettings FileRenderer::readMode(const nlohmann::json& data) const {
    RenderModeSettings settings;
    const nlohmann::json& objects = data.at(renderObjectsField);
    for (const std::string& name : renderObjectNames) {
        settings.objects.push_back(readCell(objects.at(name)));
    }

    settings.blockedBackground = readColor(data, blockedBackgroundField);
    settings.statusBackground = readColor(data, statusBackgroundField);
    return settings;
}

bool FileRenderer::loadSettings() {
    setDefaultSettings();

    try {
        std::ifstream file(visualizationConfigPath);
        if (!file.is_open()) {
            return false;
        }

        nlohmann::json data = nlohmann::json::parse(file);
        if (file.bad()) {
            return false;
        }

        const nlohmann::json& modes = data.at(renderModesField);
        std::vector<RenderModeSettings> settings;
        for (const std::string& name : renderModeNames) {
            settings.push_back(readMode(modes.at(name)));
        }

        setSettings(std::move(settings));
        return true;
    } catch (const std::exception&) {
        return false;
    }
}
