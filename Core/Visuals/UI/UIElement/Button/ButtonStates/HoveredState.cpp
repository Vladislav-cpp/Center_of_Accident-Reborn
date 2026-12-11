#include "HoveredState.h"
#include "PressedState.h"

std::unique_ptr<IButtonState> HoveredState::HandleEvent(const sf::Event& event) {
		if( const auto* e = event.getIf<sf::Event::MouseButtonPressed>(); 
				e && e->button == sf::Mouse::Button::Left ) {
			
			return std::make_unique<PressedState>();
		}

		return nullptr;
}
