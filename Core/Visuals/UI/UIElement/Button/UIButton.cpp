#include "UIButton.h"


#include <iostream>

void UIButton::Draw(sf::RenderWindow& app, float time) {
    m_state->UpdateState();

    UIElement::Draw(app, time);
}


bool UIButton::HandleEvent(const sf::Event& e) {
    m_state->HandleEvent(e);

    return false;
}
