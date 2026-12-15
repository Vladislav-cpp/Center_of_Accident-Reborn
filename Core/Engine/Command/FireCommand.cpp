#include "FireCommand.h"
#include "PlayerCharacter.h"
#include "CharacterFactory.h"
#include "Projectile.h"

#include <SFML/System/Vector2.hpp>

void FireCommand::Execute() {
	auto player = dynamic_pointer_cast<PlayerCharacter>(m_pObject);
	auto& NestedStats = player->GetStats()->GetNestedStats("Chuck");

	auto ch = CharacterFactory::Instance().CreateMapObject<Projectile>(NestedStats);
	ch->Init(player->GetStats()->GetCoord(), m_vMousePosition);
}

void FireCommand::SetMousePosition(sf::Vector2f position) {
	m_vMousePosition = position;
}

sf::Vector2f FireCommand::GetMousePosition() {
	return m_vMousePosition;
}
