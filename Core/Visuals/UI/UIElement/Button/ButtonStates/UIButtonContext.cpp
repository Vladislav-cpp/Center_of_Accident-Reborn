#include "UIButton.h"
#include "ActionHandler.h"
#include "Window.h"

#include <SFML/System/Vector2.hpp>

bool UIButtonContext::HandleEvent(const sf::Event& event) {
    if( !m_state.get() ) UpdateState();
    
    hasEvent = true;

    const bool isMouseInside = m_element->Contains( m_element->m_window.GetMousePosition() );

    if(!isMouseInside) { // TODO кароче тут ващє не понятно а якщо сюда не прийде івент то в нас залишится попередній стан треба якось скмдати його
        if( dynamic_cast<DefaultState*>(m_state.get()) ) return false;

        SetState(std::move(std::make_unique<DefaultState>()));
        return false;
    }

    auto newState = m_state->HandleEvent(event);

    if( newState != nullptr ) {
		SetState(std::move(newState));
    }

    return true;
}

void UIButtonContext::SetState(std::unique_ptr<IButtonState> newState) {
    if(!newState || newState == m_state) return;

    if( dynamic_cast<PressedReleasedState*>(newState.get()) ) {
        m_element->Click();
    }

	auto stateData = m_element->FindStyle(*newState);

    std::filesystem::path texturePath(m_element->m_sBaseTextureFile);

    // TODO якщо дати нема то картинка скинеться на дефолтну але stateData для неї не приміниться і буде не вірний стан
    if(stateData) {
        m_element->m_vFrameOffset = *stateData->padding;

        const std::string textureSuffix(stateData->textureSuffix);

        texturePath.replace_extension();
        texturePath += textureSuffix + ".png";
    }

    //if(/*std::filesystem::is_regular_file(texturePath) &&*/ texturePath != m_StateTextureFile) {
		auto previousTextureFile = m_StateTextureFile;
        m_StateTextureFile = texturePath.string();
        m_element->Reload(m_StateTextureFile);

        std::cerr << "Texture updated from: " << previousTextureFile << std::endl;
        std::cerr << "Texture updated to: " << m_StateTextureFile << std::endl << std::endl;

        if("Resources/Images/MainMenuScreen/Buttons/PlayOffline.png" == m_StateTextureFile) {
            // Handle specific texture update logic for PlayOffline.png
           // __debugbreak();
        }
    //}


    m_state = std::move(newState);
}

void UIButtonContext::UpdateState() {

    if( !m_state.get() ) {
		SetState(std::move(std::make_unique<DefaultState>()));
        return;
	}

    if( !hasEvent && !m_StateTextureFile.empty() /*&& m_element->m_sBaseTextureFile != m_StateTextureFile*/ ) {

        HandleEvent( ActionHandler::Instance().SimulateEvent() );
    }

    hasEvent = false;
}


