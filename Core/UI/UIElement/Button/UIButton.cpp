#include "UIButton.h"


#include <iostream>

void UIButton::Draw(sf::RenderWindow& app, float time) {
    //if( !hasEvent && !m_StateTextureFile.empty() && m_sBaseTextureFile != m_StateTextureFile ) {

    //    HandleEvent( ActionHandler::Instance().SimulateEvent() );
    //}

    //hasEvent = false;
    m_state->UpdateState();

    //_sleep(500);
    UIElement::Draw(app, time);
}


bool UIButton::HandleEvent(const sf::Event& e) {
   // hasEvent = true;
    m_state->HandleEvent(e);

    return false;
}
