#include "WorldView.h"
#include "ObjectStats.h"

using namespace reflection;

REFLECT_TYPE(IWorldView,
    BASES_WRAPPER( make_base<IWorldView, UIElement>() ),
    FIELDS_WRAPPER(),
    METHODS_WRAPPER()
)

void IWorldView::UpdateProperties() {
	if(m_pStats) {
		SetCoord( m_pStats->GetCoord() );

		if( m_pStats->HasStat(StatType::RotationAngle) ) {
			auto rt = *m_pStats->GetDS(StatType::RotationAngle);
			GetSprite().rotate( sf::degrees(rt) );
			GetSprite().setRotation( sf::degrees(rt) );
		}

	}
}

void IWorldView::Draw(sf::RenderWindow& app, float time) {
	//UpdateProperties();

	UIElement::Draw(app, time);
}
// написать тут всі можливі функції оновлення даних і додавати їх в IWorldView::Draw потім перенести в Update
