#include "WorldView.h"
#include "ObjectStats.h"

void IWorldView::UpdateProperties() {
	if(m_pStats) {
		SetCoord( m_pStats->GetCoord() );

		if( auto rt = *m_pStats->GetDS(StatType::RotationAngle); rt != 0 ) {
			GetSprite().rotate( sf::degrees(rt) );
			GetSprite().setRotation( sf::degrees(rt) );
		}

	}
}

void IWorldView::Draw(sf::RenderWindow& app, float time) {

	UpdateProperties();

	UIElement::Draw(app, time);
}
// написать тут всі можливі функції оновлення даних і додавати їх в IWorldView::Draw потім перенести в Update
