#include "PressedState.h"
#include "HoveredState.h"
#include "PressedReleasedState.h"
#include <iostream>

static const char* EventName(const sf::Event& e) {
    if (e.is<sf::Event::MouseButtonPressed>())  return "MouseButtonPressed";
    if (e.is<sf::Event::MouseButtonReleased>()) {
    return "MouseButtonReleased";
}
    if (e.is<sf::Event::MouseMoved>())          return "MouseMoved";
    if (e.is<sf::Event::MouseEntered>())        return "MouseEntered (empty/sim)";
    if (e.is<sf::Event::MouseLeft>())           return "MouseLeft";
    if (e.is<sf::Event::FocusLost>())           return "FocusLost";
    if (e.is<sf::Event::FocusGained>())         return "FocusGained";
    if (e.is<sf::Event::MouseMovedRaw>())         {
        return "MouseMovedRaw";
	}
    return "other";
}

std::unique_ptr<IButtonState> PressedState::HandleEvent(const sf::Event& event) {

    //const bool leftDown = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
   // std::cerr << "[Pressed] event=" << EventName(event) << " leftDown=" << leftDown << "\n";

	if(event.is<sf::Event::MouseButtonPressed>()) return nullptr;

    if( event.is<sf::Event::MouseButtonReleased>() ) {

        return std::make_unique<PressedReleasedState>();
    } else if( !sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) ) {

     //   return std::make_unique<HoveredState>();
    }

    return nullptr;
}
