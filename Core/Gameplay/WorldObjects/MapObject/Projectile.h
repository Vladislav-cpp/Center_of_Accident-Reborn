#pragma once
#include "AICharacter.h"
#include "utility.h"
#include <SFML/Graphics.hpp>
#include <numbers>

class Projectile : public AICharacter {
	public:
	virtual ~Projectile() {};
	Projectile() {};

	void Init(sf::Vector2f startCoord, sf::Vector2f targetCoord) {
		m_vStartCoord = startCoord;
		m_vTargetCoord = targetCoord;

		m_pStats->SetCoord(m_vStartCoord);

		if(m_vStartCoord.x == 0 && m_vStartCoord.y == 0) __debugbreak();

		auto [st_x, st_y] = m_vStartCoord;
		auto [tg_x, tg_y] = m_vTargetCoord;

		//float deltaX = tg_x - st_x;
		//float deltaY = tg_y - st_y;

		float deltaX = tg_x - st_x;
		float deltaY = tg_y - st_y;

		std::tie(m_vDirection.x, m_vDirection.y) = utility::normalize(deltaX, deltaY);
		// if(m_vDirection.x==0 && m_vDirection.y==0) __debugbreak();

		float angle = atan2(deltaY, deltaX) * 180.0f / std::numbers::pi;

		m_pStats->Apply( {.stat = StatType::RotationAngle, .type = ModifierType::Set, .value = angle, } );
	}

	void Move(sf::Vector2f offset) override {
		AICharacter::Move(offset);
		// TODO : add function out of bouns
		//if( m_vCoord.x < 0 || m_vCoord.y < 0 ||  m_vCoord.x > 10000 || m_vCoord.y > 10000) { OnHit(); }
	}

	public:
	void OnHit() { 
		m_pStats->Apply( 
			{
				.stat = StatType::PiercingPower,
				.type = ModifierType::Set,
				.value = 0
			}
		);
	}

	public:
	sf::Vector2f m_vStartCoord;
	sf::Vector2f m_vTargetCoord;
	sf::Vector2f m_vDirection;
};

