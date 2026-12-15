#include "AIManager.h"
#include "CharacterFactory.h"
#include "Config.h"
#include "ICharacterStats.h"
#include "AICharacter.h"
#include "World.h"

#include <cmath>
#include <limits>

void AIManager::Update(float dt, bool bExecuteCommands) {
	for(auto& point : m_xSpawnPoints) {

		if( point.m_iSpawned >= point.m_iMaxBots || !point.m_xSpawnTimer.IsFinished() ) continue;

		int botsToSpawn = std::min(point.m_iBotsPerSpawn, point.m_iMaxBots - point.m_iSpawned);

		for(int i = 0; i < botsToSpawn; ++i) {
			SpawnBotAt(point);
		}

		point.m_xSpawnTimer.Restart();
	}

	UpdateTargets();

	if( !bExecuteCommands ) return;

	for( auto& ai : WAIPlayers() ) {
		for( auto& comand : ai->GetController()->GenerateCommands(dt) ) {
			comand->Execute();
		}
	}
}

void AIManager::SpawnBotAt(SpawnPoint& point) {
	++point.m_iSpawned;

	auto bot = CharacterFactory::Instance().CreateMapObject<AICharacter>(GlobalObjectStats[0]);
	bot->SetCoord(point.m_vPos);
	bot->SetID( ++specialID );

	if( const auto& nearestPlayer = FindNearestEnemy(bot->Coord()) ) bot->SetEnemyPlayer(nearestPlayer);
}


// TODO LP : if we hawe alot of ai or alot of players we can optimize this function 
// by caching the nearest player for each ai and only updating it when the player moves a certain distance or when a new player joins the game.
void AIManager::UpdateTargets() {
	for( auto ai : WAIPlayers() ) {

		auto target = ai->EnemyPlayer();

		if( target == nullptr|| target->IsInvulnerable() ) {
			ai->SetEnemyPlayer( FindNearestEnemy(ai->Coord()) );
		}
	}
}

std::shared_ptr<PlayerCharacter> AIManager::FindNearestEnemy(const sf::Vector2f& pos) {

	std::shared_ptr<PlayerCharacter> nearest = nullptr;
	float minDistSq = std::numeric_limits<float>::max();

	for( const auto& player : WHumanPlayers() ) {

		if( player->IsInvulnerable() ) continue;
		auto diff = player->Coord() - pos;
		float distSq = diff.x * diff.x + diff.y * diff.y;

		if( distSq < minDistSq ) {
			minDistSq = distSq;
			nearest = player;
		}
	}

	return nearest;
}
