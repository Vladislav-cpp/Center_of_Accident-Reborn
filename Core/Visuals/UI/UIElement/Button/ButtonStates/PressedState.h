#pragma once

#include "IButtonState.h"

class PressedState : public IButtonState {
public:
	virtual ~PressedState() = default;

public:
	virtual std::unique_ptr<IButtonState> HandleEvent(const sf::Event& event) override;
};