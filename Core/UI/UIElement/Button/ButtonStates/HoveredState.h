#pragma once

#include "IButtonState.h"

class HoveredState : public IButtonState {
public:
	virtual ~HoveredState() = default;

public:
	virtual std::unique_ptr<IButtonState> HandleEvent(const sf::Event& event) override;
};