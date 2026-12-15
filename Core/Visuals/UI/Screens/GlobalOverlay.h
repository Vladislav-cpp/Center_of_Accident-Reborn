#pragma once
#include "UIElement.h"
#include "Screen.h"
#include "net_connectionState.h"

class EventBus;
class Window;

class GlobalOverlay : public Screen {
	public:
	GlobalOverlay(Window& window, std::shared_ptr<EventBus> m_mUIEvents);

	virtual bool HandleEvent(const sf::Event& e) override { return true; }; // eate all event !!!!
	virtual void Update(float dt) override;
	virtual void Draw(sf::RenderWindow&	renderWindow, float dt) override;

	void RefreshStatus(net::ConnectionState state);

	virtual void OnOpen() override {};
	virtual void OnClose() override {};

	private:
	UIElement* m_uConnectionStatus = nullptr;

};
