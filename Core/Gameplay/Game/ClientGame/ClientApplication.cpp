#include "ClientApplication.h"

#include "GameController.h"
#include "ClientNetworkSystem.h"
#include "Window.h"
#include "ScreenManager.h"
#include "Config.h"
#include "TimeSystem.h"
#include "EventBus.h"
#include "GameState.h"
#include "ActionHandler.h"
#include "World.h"

ClientApplication::ClientApplication() {
	Initialize();
}

ClientApplication::~ClientApplication() {
	delete m_mGame;
	delete m_mScreens;
	delete m_mNetwork;
	delete m_mState;
	delete m_mModelEvents;
	delete m_mWindow;
	delete m_mRenderWindow;
}

void ClientApplication::Initialize() {
	m_mRenderWindow = new sf::RenderWindow(
		//sf::VideoMode({1000, 563}),
		//sf::VideoMode({1600, 1200}),
		sf::VideoMode({1920, 1200}),
		"Accident Center 2",
		sf::State::Windowed
	);

	


	ActionHandler::Instance().SetWindow(m_mRenderWindow);

	m_mModelEvents			= new EventBus();
	m_mWindow				= new Window(*m_mRenderWindow);
	m_mState				= new GameState();
	m_mState->m_xNetData	= std::make_shared<NetData>();
	m_mNetwork				= new ClientNetworkSystem(	*m_mModelEvents );
	m_mScreens				= new ScreenManager(		*m_mWindow, *m_mModelEvents );
	m_mGame					= new GameController(		*m_mState, *m_mModelEvents, *m_mNetwork );


	CFG().windowWidth = 1000;
	CFG().windowHeight = 563;



	m_mScreens->Initialize();

	SubscribeToEvents();
}

void ClientApplication::Run() {

	m_mNetwork->Connect(
		"192.168.1.102", //TODO брати з функції яка буде дивитись в Config але знатиме чи це локалка чи сервер
						 //TODO тут щє треба резолвити повторне перепідключення  -  в випадку якщо не можемопідключитись викидати в мейн меню
		60000
	);

	while( m_mRenderWindow->isOpen() ) {

		const float dt = TimeSys().Tick();

		m_mNetwork->Update();

		ProcessEvents();

		Update(dt);

		Draw(dt);
		
		//TODO we need can be left and need have limit FPS
	}
}

void ClientApplication::ProcessEvents() {

	while( auto event = m_mRenderWindow->pollEvent() ) {

		// перевірка на закриття вікна
		if( event->is<sf::Event::Closed>() ) {

			m_mRenderWindow->close(); //TODO тут треба закрити всі підсистеми, а не тільки вікно і закрити процес 
			//TODO add save game state or ask user if he want save game state

			break;
		}

		// перевіряємо чи це натиск на UI
		// перевірити чи наша програма в фокусі
		if(m_mScreens->HandleEvent(*event)) {
			continue;
		}

		ActionHandler::Instance().ActionsImput(*event);//TODO тут біда з цією обробкою подій треба якось це покращити 
													   // хоча поки непогано m_mScreens заберає події на себе 
													   // ActionHandler сам знає коли кнопки відпустились 

		// якщо це не натиск на UI, то дивимось хто в нас щє приймає клікі
	}

	// івенти не генеруються якщо ми холдимо кнопки тому це не в циклі 
	// біда в тому якщо буде холд потрібен для UI то ми це не зловимо тому треба щось придумать кращє

	InputState input = ActionHandler::Instance().Update();

	if(m_mState->m_xPlayer) m_mGame->HandleEvent(input);

}

void ClientApplication::Draw(float dt) {
	m_mRenderWindow->clear();

	m_mScreens->Draw(*m_mRenderWindow, dt);

	if(m_mState->mode == ApplicationMode::OnlineGame || m_mState->mode == ApplicationMode::OfflineGame) {
		for(const auto& ob : WAllObjects()) {
			ob->GetObjectUI()->Draw(*m_mRenderWindow, dt);

			utility::DrawDebug( *m_mRenderWindow, ob->GetObjectUI()->GetUI(UIType::Body)->GetSprite(), ob->GetStats()->GetName() );
		}
	}

	m_mRenderWindow->display();
}

void ClientApplication::UpdateOnlineGame(float dt) {


	m_mGame->UpdateOnline(dt);
}

void ClientApplication::UpdateOfflineGame(float dt) {

	m_mGame->UpdateOffline(dt);
}

#include "ClientApplicationExtensions.inl"