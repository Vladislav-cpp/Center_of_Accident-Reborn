#include "DestructibleObject.h"

void DestructibleObject::ApplyDamage(float damage) {
	
	m_pStats->Apply( 
		{
			.stat = StatType::Health,
			.type = ModifierType::Sub,
			.value = damage
		}
	);
}
