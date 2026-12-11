#include "MovableObject.h"

void MovableObject::Move(sf::Vector2f offset) {
	SetCoord(m_pStats->GetCoord() + offset);
}
