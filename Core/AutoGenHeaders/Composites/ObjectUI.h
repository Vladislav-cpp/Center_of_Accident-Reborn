#pragma once

#include <map>

#include "WorldView.h"
#include "UIType.h"
#include "HPLabel.h"

class IObjectUI {
public:
	IObjectUI() = default;
	IObjectUI(const ObjectStats* stats) {
		SetStats(stats);
	}
	virtual ~IObjectUI() {
		for(auto const& [type, view] : m_vUIViews) {
			delete view;
		}
	}

	void ChangeUIState(UIState newState) {
	
		for(auto const& [type, view] : m_vUIViews) {
			view->ChangeState(newState);
		}
	}

	void SetStats(const ObjectStats* stats) {
		m_pStats = stats;
	}

	void AddUI(UIType type, IWorldView* wvElement) {
		wvElement->SetInfo(m_pStats);
		m_vUIViews[type] = wvElement;

		wvElement->Reload();
	}

	IWorldView* GetUI(UIType type) const {
		auto it = m_vUIViews.find(type);
		return (it != m_vUIViews.end()) ? it->second : nullptr;
	}

	void AddHPLabel() {
		sf::Sprite& sprite = GetUI(UIType::Body)->GetSprite();
	
		auto bounds = sprite.getLocalBounds(); // Rect<float>
		sf::Vector2f scale = sprite.getScale();
	
		sf::Vector2f size = {
			bounds.size.x * scale.x,	// width
			bounds.size.y * scale.y		// height
		};

		HPLabel* hpLable = new HPLabel(size);
		hpLable->SetInfo(m_pStats);

		AddUI( UIType::HealthLabel, hpLable );

		//if( auto dOb = std::dynamic_pointer_cast<DestructibleObject>(object) ) dOb->SubscribeOnHpChange( [hpLable](int hp){ hpLable->SetHP(hp); } );
		//else std::cerr << "Reflection error: dynamic_pointer_cast - not DestructibleObject!\n";
	}

public:
	void Draw(sf::RenderWindow& window, float time) const {
		for(auto const& [type, view] : m_vUIViews) {
			view->UpdateProperties();
			view->Draw(window, time);
		}
	}

private:
	// TODO : кароче тут мабуть мапа не підійде бо тут треба порядок малювання UI елементів, тому треба буде зробити щось інше поки так
		std::map<UIType, IWorldView*> m_vUIViews;

		const ObjectStats* m_pStats = nullptr;
};