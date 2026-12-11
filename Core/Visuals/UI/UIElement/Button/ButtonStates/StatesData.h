#pragma once
// ButtonStyle.h

#include <optional>
#include <SFML/System/Vector2.hpp>

struct StatesData {
    std::string textureSuffix;
    std::optional<sf::Vector2i> padding;
};
