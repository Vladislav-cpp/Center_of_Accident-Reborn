#pragma once
#include <SFML/Window/Event.hpp>
#include <UIElement.h>
#include <UIEventEvents.h>
#include <EventBus.h>

class ScreenManager;
class Window;

class Screen : public UIElement {
	public:
	Screen(Window& window, std::shared_ptr<EventBus> m_mUIEvents) : m_mUIEvents(m_mUIEvents), m_mWindow(window) {
		m_xType = UIType::Screen;
	}

	virtual ~Screen() = default;

	public:
	virtual void OnOpen() = 0;
	virtual void OnClose() = 0;

	public:
	ScreenSubType GetSubType() const { return m_xSubType; }

	public:
	virtual bool HandleEvent(const sf::Event&) = 0;
	virtual void Draw(sf::RenderWindow&	renderWindow, float dt) override { UIElement::Draw(renderWindow, dt);  }; // TODO wrong Draw

	protected:
	virtual void Update(float dt = 0) = 0;

	protected:
	std::shared_ptr<EventBus> m_mUIEvents = nullptr;

	ScreenSubType m_xSubType = ScreenSubType::None;

	Window& m_mWindow;
};
