#include "StaticObject.h"

void StaticObject::SetCoord(sf::Vector2f coord) {
	m_pStats->SetCoord(coord);
}

sf::Vector2f StaticObject::Coord() const {
	return m_pStats->GetCoord();
}

void StaticObject::SetID(int32_t ID) {
	m_pStats->SetID(ID);
}

int32_t StaticObject::ID() {
	return m_pStats->GetID();
}

void StaticObject::SetController(std::unique_ptr<IPlayerController> controller) {
	controller->SetPlayer( this->shared_from_this() );
	m_pController = std::move( controller );
}



