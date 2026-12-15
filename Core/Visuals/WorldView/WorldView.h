#pragma once

#include "UIElement.h"

class ObjectStats;

class IWorldView : public UIElement {
	REFLECTION_FRIEND;
public:
	IWorldView() = default;
	virtual ~IWorldView() = default;

	virtual IWorldView* Clone() const {
		return new IWorldView(*this);
	}

	virtual void SetInfo(const ObjectStats* stats) {
		m_pStats = stats;
	}
	virtual void UpdateProperties();

	virtual void Draw(sf::RenderWindow& app, float time) override;

protected:
	const ObjectStats* m_pStats = nullptr;
};

