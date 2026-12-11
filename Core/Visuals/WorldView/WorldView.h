#pragma once

#include "UIElement.h"

class ObjectStats;

class IWorldView : public UIElement {
public:
	IWorldView() = default;
	virtual ~IWorldView() = default;

	virtual void SetInfo(const ObjectStats* stats) {
		m_pStats = stats;
	}
	virtual void UpdateProperties();

	virtual void Draw(sf::RenderWindow& app, float time) override;

protected:
	const ObjectStats* m_pStats = nullptr;
};

