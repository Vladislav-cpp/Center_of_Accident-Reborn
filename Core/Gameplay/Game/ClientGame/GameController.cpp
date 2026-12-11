#include "GameController.h"

#include <SFML/Window/Event.hpp>

#include "ClientNetworkSystem.h"
#include "GameState.h"

#include "CharacterFactory.h"
#include "ICharacterStats.h"
#include "HumenPlayerController.h"
#include "ActionHandler.h"
#include "World.h"
#include "InputState.h"
#include "SoundManager.h"
#include "AICharacter.h"
#include "Projectile.h"


void GameController::InitializeOnline(uint32_t myID) {

	// create local player
	m_mState.m_xPlayer = CharacterFactory::Instance().CreateMapObject<PlayerCharacter>(GlobalObjectStats[1]);
	m_mState.m_xPlayer->SetID(myID);
	m_mState.m_xPlayer->SetCoord( {100, 100} ); // координати брати з нетворку з серваку
}

void GameController::InitializeOffline() {
	// create local player
	m_mState.m_xPlayer = CharacterFactory::Instance().CreateMapObject<PlayerCharacter>(GlobalObjectStats[1]);
	
	m_mState.m_xPlayer->SetCoord( {100, 100} );

	m_mAIManager = std::make_unique<AIManager>();

	//TODO додати скрипт як спавнити аі і таке всяке, поки просто заспавним вручну
	SpawnPoint point1;

	point1.m_iBotsPerSpawn	= 3;
	point1.m_iMaxBots		= 20;
	point1.m_vPos			= {500, 500};

	m_mAIManager->AddSpawnPoint(point1);
}

void GameController::UpdateOnline(float dt) {
	if(m_mState.m_xNetData->mstate != MatchState::InProgress ) return;

	m_mNetwork.UpdateInterpolation(dt);

	for(auto& cmd : m_mCommand) {

		if(MovementCommand* movement = dynamic_cast<MovementCommand*>(cmd.get()) ) {

			movement->SetDT(dt);
			movement->Execute();

			//m_mNetwork.SendCommand( cmd.get() );
			continue;
		}

		SoundMg().PlaySound("Resources/sound and music/shot.ogg");
		m_mNetwork.SendCommand( cmd.get() );

	}

	m_mNetwork.SendPlayerState(m_mState.m_xPlayer);

	m_mCommand.clear();
}

void GameController::UpdateOffline(float dt) {

	for(auto& c : m_mCommand) {

		if(MovementCommand* movement = dynamic_cast<MovementCommand*>(c.get()) ) {
			movement->SetDT(dt);
		} else {
			//SoundMg().PlaySound("Resources/sound and music/shot.ogg");
		}

		//c->Execute();
	}

	m_mAIManager->Update(dt, false);

	Commands allCommands;

	for (auto& ai : WAIPlayers()) {

		auto commands = ai->GetController()->GenerateCommands(dt);

		allCommands.m_mAIs.insert(
			allCommands.m_mAIs.end(),
			std::make_move_iterator(commands.begin()),
			std::make_move_iterator(commands.end())
		);
	}

	for (auto& pr : WProjectiles()) {

		auto commands = pr->GetController()->GenerateCommands(dt);

		allCommands.m_mProjectile.insert(
			allCommands.m_mProjectile.end(),
			std::make_move_iterator(commands.begin()),
			std::make_move_iterator(commands.end())
		);
	}

	allCommands.m_mPlayers = std::move(m_mCommand);

	m_mWorldSimulation->Update( std::move( allCommands ) );
}


bool GameController::HandleEvent(const InputState& state) {
	//if( !m_mCommand.empty() ) return false;
	
	auto commands = m_mState.m_xPlayer->GetHumenController().GenerateCommands(state);

	if( commands.empty() ) return false;

	m_mCommand = std::move(commands);
	return true;
}
