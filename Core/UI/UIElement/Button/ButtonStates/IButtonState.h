#pragma once

#include <string_view>
#include <memory>
#include <SFML/Window/Event.hpp>

class IButtonState {
public:
	virtual ~IButtonState() = default;

public:
	virtual std::unique_ptr<IButtonState> HandleEvent(const sf::Event& event) = 0;
};