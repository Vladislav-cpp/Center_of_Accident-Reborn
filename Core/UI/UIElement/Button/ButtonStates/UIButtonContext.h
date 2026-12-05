#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>

#include <memory>
#include <string_view>
#include <utility>

#include "IButtonState.h"
#include "DefaultState.h"
#include "PressedReleasedState.h"

class UIButton;

class UIButtonContext {
public:
    explicit UIButtonContext(UIButton* element, sf::RenderWindow* window)
        : m_element(element),
          m_window(window),
          m_state(nullptr) {}

    bool HandleEvent(const sf::Event& event);

    void SetState(std::unique_ptr<IButtonState> newState);

    void UpdateState();

    //std::string_view GetTextureSuffix() const {
    //    return m_state->GetTextureSuffix();
    //}

private:
	bool hasEvent = false;
    UIButton* m_element;
    sf::RenderWindow* m_window;

	std::string m_StateTextureFile;

    std::unique_ptr<IButtonState> m_state;
};