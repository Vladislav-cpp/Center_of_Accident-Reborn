#include "MainMenuScreen.h"
#include "Config.h"
#include "SoundManager.h"

#include "HoveredState.h"
#include "PressedState.h"
#include "DefaultState.h"
#include "PressedReleasedState.h"

#include <SFML/System/Vector2.hpp>

static const std::string m_sMusicMenu = "Resources/sound and music/music for the menu.ogg";

MainMenuScreen::MainMenuScreen(sf::RenderWindow* window, std::shared_ptr<EventBus> m_mUIEvents) 
							: Screen(window, m_mUIEvents), m_xCursor(sf::Cursor::Type::Arrow) {

	m_uMenu				= new UIButton(m_xWindow);
	m_uStartOffline		= new UIButton(m_xWindow);
	m_uStartOnline		= new UIButton(m_xWindow);
	m_uOption			= new UIButton(m_xWindow);

	m_uStartOffline->SetOnClick([this]() {
		OnStartOffline();
	});

	m_uStartOnline->SetOnClick([this]() {
		OnStartOnline();
	});

	m_uOption->SetOnClick([this]() {
		OnOption();
	});

	m_xSubType = ScreenSubType::MainMenu;

	// --- BACKGROUND ---"Resources/images/menu/game__menu.png" "Resources/Images/MainMenuScreen/background.png"
	m_uMenu->SetData("Resources/images/menu/game__menu.png", {0, 0}, { CFG().mapWidth, CFG().mapHeight }, 0, 0 );// прибрати це має бути в MainMenuScreen
	m_uMenu->GetxTexture().setSmooth(true);

	// --- BUTTON ---
	m_uStartOffline->m_vSpriteScale = {0.2, 0.2};
	m_uStartOffline->SetData("Resources/Images/MainMenuScreen/Buttons/PlayOffline.png", {0, 0}, {926, 408}, 0, 0 );
	m_uStartOffline->GetxTexture().setSmooth(true);
	m_uStartOffline->SetCoord({ 447.f, 130.f });
	m_uStartOffline->m_xType = UIType::MainMenuStartOffline;
	m_uStartOffline->Reload();

	m_uOption->m_vSpriteScale = {0.2, 0.2};
	m_uOption->SetData("Resources/Images/MainMenuScreen/Buttons/Settings.png", {0, 0}, {898, 385}, 0, 0 );
	m_uOption->GetxTexture().setSmooth(true);
	m_uOption->SetCoord({ 447.f, 230.f });
	m_uOption->m_xType = UIType::MainMenuOption;
	m_uOption->Reload();

	// --- MOCK START ONLINE ---
	//m_uStartOnline->CreateSimpleSquare({ 130u, 50u }, sf::Color::Green);
	m_uStartOnline->m_vSpriteScale = {0.2, 0.2};
	m_uStartOnline->SetData("Resources/Images/MainMenuScreen/Buttons/PlayOnline.png", {0, 0}, {905, 346}, 0, 0 );
	m_uStartOnline->GetxTexture().setSmooth(true);
	m_uStartOnline->SetCoord({ 447.f, 330.f });
	m_uStartOnline->m_xType = UIType::MainMenuStartOnline;
	m_uStartOnline->Reload();

    m_uStartOffline->SetStatesData<DefaultState>( StatesData{ .textureSuffix = "", .padding = sf::Vector2i{-13, -68} });
    m_uStartOffline->SetStatesData<HoveredState>( StatesData{ .textureSuffix = "Over", .padding = sf::Vector2i{-21, -22} });
    m_uStartOffline->SetStatesData<PressedState>( StatesData{ .textureSuffix = "Pressed", .padding = sf::Vector2i{11, 12} });
    m_uStartOffline->SetStatesData<PressedReleasedState>( StatesData{ .textureSuffix = "Pressed", .padding = sf::Vector2i{11, 12} });

    m_uStartOnline->SetStatesData<DefaultState>( StatesData{ .textureSuffix = "", .padding = sf::Vector2i{-10, -13} });
    m_uStartOnline->SetStatesData<HoveredState>( StatesData{ .textureSuffix = "Over", .padding = sf::Vector2i{-23, -11} });
    m_uStartOnline->SetStatesData<PressedState>( StatesData{ .textureSuffix = "Pressed", .padding = sf::Vector2i{-9, -9} });
    m_uStartOnline->SetStatesData<PressedReleasedState>( StatesData{ .textureSuffix = "Pressed", .padding = sf::Vector2i{-9, -9} });

    m_uOption->SetStatesData<DefaultState>( StatesData{ .textureSuffix = "", .padding = sf::Vector2i{7, -32} });
    m_uOption->SetStatesData<HoveredState>( StatesData{ .textureSuffix = "Over", .padding = sf::Vector2i{-23, 3} });
    m_uOption->SetStatesData<PressedState>( StatesData{ .textureSuffix = "Pressed", .padding = sf::Vector2i{8, 8} });
    m_uOption->SetStatesData<PressedReleasedState>( StatesData{ .textureSuffix = "Pressed", .padding = sf::Vector2i{8, 8} });

	// --- MUSIC ---	
	//SoundMg().PlayMusic( m_sMusicMenu, true, 70.f );

	// --- CURSOR ---
	m_xWindow->setMouseCursor(m_xCursor);

	// --- VIEW ---
	auto size = m_xWindow->getSize();

	m_xView = sf::View(
		sf::Vector2f{ size.x * 0.5f, size.y * 0.5f },
		sf::Vector2f{ float(size.x), float(size.y) }
	);

	m_xView.setViewport( { {0.f, 0.f}, {1.f, 1.f} } );
	m_xWindow->setView(m_xView);
}

MainMenuScreen::~MainMenuScreen() {
	delete m_uMenu;
	delete m_uStartOffline;
	delete m_uStartOnline;
	delete m_uOption;
}

bool MainMenuScreen::HandleEvent(const sf::Event& e) {
	const auto* mouse = e.getIf<sf::Event::MouseButtonPressed>();
	//if( mouse == nullptr || mouse->button != sf::Mouse::Button::Left ) return false;
	
	auto mousePos = sf::Mouse::getPosition(*m_xWindow);

	if( m_uStartOffline->Contains(mousePos) ) {

		return m_uStartOffline->HandleEvent(e);
	} else if( m_uOption->Contains(mousePos) ) {

		return m_uOption->HandleEvent(e);
	} else if( m_uStartOnline->Contains(mousePos) ) {

		return m_uStartOnline->HandleEvent(e);
	}

	return false;
}

void MainMenuScreen::Draw(float dt) {

	m_uMenu->Draw(*m_xWindow);

	m_uStartOffline->Draw(*m_xWindow);
	m_uOption->Draw(*m_xWindow);
	m_uStartOnline->Draw(*m_xWindow);
}

void MainMenuScreen::OnStartOffline() {
	
	m_mUIEvents->Publish( ButtonPressed{ m_uStartOffline->m_xType } );

	//SoundMg().StopMusic( m_sMusicMenu );

	//ClientGame::SendGameRequest()
}

void MainMenuScreen::OnStartOnline() {
	
	m_mUIEvents->Publish( ButtonPressed{ m_uStartOnline->m_xType } );

	//SoundMg().StopMusic( m_sMusicMenu );

	//ClientGame::SendGameRequest()
}

void MainMenuScreen::OnOption() {
	
	m_mUIEvents->Publish( ButtonPressed{ m_uOption->m_xType } );

	//SoundMg().StopMusic( m_sMusicMenu );
}