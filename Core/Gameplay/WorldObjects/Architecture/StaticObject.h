#pragma once

#include <functional>
#include <memory>

#include "IPlayerController.h"
#include "ObjectUI.h"
#include "ObjectStats.h"

class ClientNetworkSystem;

class StaticObject : public std::enable_shared_from_this<StaticObject> {
	friend class ClientNetworkSystem; // -+
	using CoordCallback = std::function<void(const sf::Vector2f&)>;

	public:
	virtual ~StaticObject() = default;
	StaticObject() = default;

	public:
	void AddUIObject(std::unique_ptr<IObjectUI> ui) {
		m_pUI = std::move(ui);

	}

	void AddStats(std::unique_ptr<ObjectStats> stats) {
		m_pStats = std::move(stats);
	}

	public:
	virtual void SetCoord(sf::Vector2f coord);
	virtual sf::Vector2f Coord() const;
	virtual void SetID(int32_t ID);
	virtual int32_t ID();
	virtual ObjectStats* const GetStats() const { return m_pStats.get(); }

	public:
	void SetController(std::unique_ptr<IPlayerController> controller);
	std::unique_ptr<IPlayerController>& GetController() { return m_pController; };

	const IObjectUI* GetObjectUI() const { return m_pUI.get(); }

	protected:
	std::unique_ptr<IPlayerController> m_pController;
	std::unique_ptr<IObjectUI> m_pUI;
	std::unique_ptr<ObjectStats> m_pStats;
};

