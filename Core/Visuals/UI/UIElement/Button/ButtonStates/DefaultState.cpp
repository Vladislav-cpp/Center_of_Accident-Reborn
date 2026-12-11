#include "DefaultState.h"
#include "HoveredState.h"
#include "PressedState.h"

std::unique_ptr<IButtonState> DefaultState::HandleEvent(const sf::Event& event) {

    if( event.is<sf::Event::MouseMoved>() ) {

        return std::make_unique<HoveredState>();
    } else if(const auto* e = event.getIf<sf::Event::MouseButtonPressed>(); e && e->button == sf::Mouse::Button::Left) {

        return std::make_unique<PressedState>();
    }

    return nullptr;
}