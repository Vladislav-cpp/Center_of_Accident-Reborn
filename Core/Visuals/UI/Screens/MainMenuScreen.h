#pragma once
#include "Screen.h"
#include "UIButton.h"

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class EventBus;
class Window;

class MainMenuScreen : public Screen {
public:
	MainMenuScreen(Window& window, std::shared_ptr<EventBus> m_mUIEvents);
	~MainMenuScreen();

public:
	virtual bool HandleEvent(const sf::Event& e) override;
	virtual void Update(float dt) override{};
	virtual void Draw(sf::RenderWindow&	renderWindow, float dt) override;

public:
	void OnStartOffline();
	void OnStartOnline();
	void OnOption();

public:
	virtual void OnOpen() override {};
	virtual void OnClose() override {};

private:
	UIButton* m_uStartOffline;
	UIButton* m_uStartOnline;
	UIButton* m_uOption;

private:
	sf::Cursor m_xCursor;

private:
	sf::View m_xView;
};
