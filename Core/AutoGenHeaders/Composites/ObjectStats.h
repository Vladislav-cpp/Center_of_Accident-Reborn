#pragma once
#include <algorithm>
#include <cstdio>
#include <initializer_list>
#include <unordered_map>
#include <stdexcept>

#include "IBuffStats.h"
#include "ICharacterStats.h"

class ObjectStats {
public:
    ObjectStats() = default;
    ObjectStats(const TStats& stats) { SetStats(stats); }


    bool Apply(const StatModifier& c) {

        auto it = m_DSstats.find(c.stat);
        if( it == m_DSstats.end() ) {
            std::fprintf(stderr, "[ObjectStats] Apply(%s, %s, %g): stat not found\n",
                         c.stat, c.type, c.value);
            return false;
        }

        float& v = it->second;
        switch(c.type) {
            case ModifierType::Set: v = c.value;  break;
            case ModifierType::Add: v += c.value; break;
            case ModifierType::Sub: v -= c.value; break;
            case ModifierType::Mul: v *= c.value; break;
            case ModifierType::Div:
                if (c.value == 0.f) {
                    std::fprintf(stderr, "[ObjectStats] Apply(%s, Div, 0): division by zero\n",
                                 c.stat);
                    return false;
                }
                v /= c.value;
                break;
        }

        return true;
    }

    // TODO : GetDS and GetSS copy past 
    const float* GetDS(StatType id) const {
        auto it = m_DSstats.find(id);

        if (it == m_DSstats.end()) {
            std::fprintf(stderr, "[ObjectStats] Get(%d): stat not found\n", static_cast<int>(id));
            return &m_DSstats.at(StatType::None);
        }

        return &it->second;
    }

    const float* GetSS(StatType id) const {
        auto it = m_DSstats.find(id);

        if(it == m_SSstats.end()) {
            std::fprintf( stderr, "[ObjectStats] Get(%d): stat not found\n", static_cast<int>(id) );
            return &m_DSstats.at(StatType::None);
        }

        return &(it->second);
    }

	const bool HasStat(StatType id) const {
		return m_DSstats.find(id)!=m_DSstats.end();
	}

	const TStats& GetNestedStats(const std::string& name) const {
		auto it = nestedStats.find(name);

		if( it==nestedStats.end() ) {
			std::fprintf( stderr, "[ObjectStats] GetNestedStats(%s): stat not found\n", name.c_str() );
			throw std::runtime_error("Nested stats not found");
		}

		return it->second;
	}

	void SetStats(const TStats& stats, sf::Vector2f pos = sf::Vector2f(0, 0)) {
		m_SSstats   = stats.Stats;
		m_DSstats   = stats.Stats;
		nestedStats = stats.additionalStats;
		name        = stats.objectName;

		m_2fCoord = pos;

        const float* tmp = &m_SSstats[StatType::None];
        m_SSstats[StatType::None] = -1;
        m_DSstats[StatType::None] = -1;
	}
    
    void SetID(int32_t ID) {
        id = ID;
    
        for( auto [name, stat] : nestedStats ) {
            stat.Stats[StatType::OwnerID] = id;
        }
    }

    int32_t GetID() const {
        return id;
    }

    std::string GetName() const {
        return name;
    }

    void SetCoord( sf::Vector2f coord) {
        m_2fCoord = coord;
    }

    const sf::Vector2f& GetCoord() const {
        return m_2fCoord;
    }

private:
    std::unordered_map<StatType, float> m_SSstats;
    std::unordered_map<StatType, float> m_DSstats;

	std::unordered_map<std::string, TStats> nestedStats; //  nested objects stats

    sf::Vector2f m_2fCoord;

    std::string name;
    int32_t id = -1;
};