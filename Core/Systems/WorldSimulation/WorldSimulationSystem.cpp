#include "WorldSimulationSystem.h"
#include "World.h"
#include "CollisionSystem.h"
#include "HealthSystem.h"
#include "Command.h"

void WorldSimulation::Update(Commands m_mCommands) {

// TODO : save all commands

	
	ExecuteCommands(m_mCommands.m_mPlayers);
	ExecuteCommands(m_mCommands.m_mAIs);
	ExecuteCommands(m_mCommands.m_mProjectile);

	CollSys().UpdateCollisions();
	HealthSys().Update();
}

void WorldSimulation::ExecuteCommands(std::vector<std::unique_ptr<Command>>& m_mCommands) {
	for(auto& cm : m_mCommands) {
		cm->Execute();
	}
}