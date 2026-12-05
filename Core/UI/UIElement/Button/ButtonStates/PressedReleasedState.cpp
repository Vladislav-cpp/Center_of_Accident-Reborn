#include "PressedState.h"
#include "HoveredState.h"
#include "PressedReleasedState.h"

std::unique_ptr<IButtonState> PressedReleasedState::HandleEvent(const sf::Event& event) {

    if( !sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) ) {

        return std::make_unique<HoveredState>();
    } else if( !event.is<sf::Event::MouseButtonReleased>() ) {

        return std::make_unique<PressedState>();
    }

    return nullptr;
}
