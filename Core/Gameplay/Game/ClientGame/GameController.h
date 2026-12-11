#pragma once
#include "HumenPlayerController.h"
#include "AIManager.h"
#include "WorldSimulationSystem.h"

class EventBus;
class GameState;
class InputState;
class ClientNetworkSystem;

namespace sf {
	class Event;
}	

class GameController {
public:
	GameController(
		GameState& state,
		EventBus& events,
		ClientNetworkSystem& net
	) : m_mState(state), m_mModelEvents(events), m_mNetwork(net) {

		m_mWorldSimulation = std::make_unique<WorldSimulation>();
	};

public:
	void InitializeOnline(uint32_t myID);
	void InitializeOffline();

public:
	void UpdateOnline(float dt);
	void UpdateOffline(float dt);

public:
	// тут обробляєм події від гравця
	bool HandleEvent(const InputState& state);

private:
	EventBus&				m_mModelEvents;
	GameState&				m_mState;
	ClientNetworkSystem&	m_mNetwork;

private:
	std::unique_ptr<WorldSimulation>		m_mWorldSimulation;
	std::unique_ptr<AIManager>				m_mAIManager;
	std::vector<std::unique_ptr<Command>>	m_mCommand;
};