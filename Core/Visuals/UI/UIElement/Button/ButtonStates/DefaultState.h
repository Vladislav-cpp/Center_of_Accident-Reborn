#pragma once

#include "IButtonState.h"

class DefaultState : public IButtonState {
public:
	virtual ~DefaultState() = default;

public:
	virtual std::unique_ptr<IButtonState> HandleEvent(const sf::Event& event) override;
};