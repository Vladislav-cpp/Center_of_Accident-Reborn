#pragma once
#include "Screen.h"
#include "UIElement.h"

class MapHUD;
class EventBus;
class PlayerCharacter;
class Window;

class BattleScreen : public Screen {
	public:
	BattleScreen(Window& window, std::shared_ptr<EventBus> m_mUIEvents);
	~BattleScreen();

	virtual bool HandleEvent(const sf::Event& e) override;
	virtual void Update(float dt) override;
	virtual void Draw(sf::RenderWindow&	renderWindow, float dt) override;

	virtual void OnOpen() override {};
	virtual void OnClose() override {};

	void SetView(sf::View* view) {m_mView = view; };

	private:
	// заготовка під HUD
	MapHUD* m_pHUD = nullptr;
	sf::View* m_mView = nullptr;
	std::shared_ptr<const PlayerCharacter> player = nullptr;
};
