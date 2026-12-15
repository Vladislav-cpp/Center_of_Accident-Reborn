#include "BattleScreen.h"
#include "MapHUD.h"
#include "Config.h"
#include "PlayerCharacter.h"
#include "Utility.h"
#include "SoundManager.h"

static const std::string m_sMusic = "Resources/sound and music/background music.ogg";


BattleScreen::BattleScreen(Window& window, std::shared_ptr<EventBus> m_mUIEvents) : Screen(window, m_mUIEvents) {

	m_xSubType = ScreenSubType::BattleScreen;

	SetData("Resources/images/background.png", {0, 0},{ CFG().mapWidth , CFG().mapHeight }, 0, 0 );


	// --- MUSIC ---
	//SoundMg().PlayMusic( m_sMusic, true, 70.f );

	// TODO m_pHUD = new MapHUD(m_xScreens.m_xSession.m_xPlayer);

	m_mUIEvents->Subscribe<HUDInitData>([this](const HUDInitData& uiData) {
		m_pHUD = new MapHUD( uiData.player);
		this->player = uiData.player;
	});

}

BattleScreen::~BattleScreen() {
	delete m_pHUD;
}

bool BattleScreen::HandleEvent(const sf::Event& e) {
	// натискання клавіш, пауза, відкриття меню і т.д.
	// приклад: якщо Escape → m_Screens.Push(std::make_unique<PauseScreen>(m_Window, m_Screens));
	return false;
}

void BattleScreen::Update(float dt) {
	if (!m_mView || !player) return;

	const float deadZoneRadius = 100.f; // radius of the "imaginary circle" in pixels (move to CFG() if you like)

	sf::Vector2f camCenter = m_mView->getCenter();
	sf::Vector2f playerPos = player->Coord();

	sf::Vector2f offset = playerPos - camCenter;
	float dist = std::sqrt(offset.x * offset.x + offset.y * offset.y);

	if (dist > deadZoneRadius) {
		// Direction from camera to player
		sf::Vector2f dir = offset / dist;

		// Place the camera so the player is exactly on the circle's edge
		camCenter = playerPos - dir * deadZoneRadius;
	}

	// Keep the camera inside the map
	camCenter = utility::ClampToMap(camCenter,
	                                CFG().windowWidth, CFG().windowHeight,
	                                CFG().mapWidth, CFG().mapHeight);

	m_mView->setCenter(camCenter);
	//m_xWindow->setView(*m_mView); TODO
}

void BattleScreen::Draw(sf::RenderWindow& renderWindow, float dt) {
	Update(dt);

	if( m_pHUD ) m_pHUD->Draw(renderWindow, dt);

	Screen::Draw(renderWindow, dt);
}
