#pragma once

#include "IButtonState.h"

class PressedReleasedState : public IButtonState {
public:
	virtual ~PressedReleasedState() = default;

public:
	virtual std::unique_ptr<IButtonState> HandleEvent(const sf::Event& event) override;
};