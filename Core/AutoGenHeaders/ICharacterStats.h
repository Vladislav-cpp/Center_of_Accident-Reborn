#pragma once

#include <SFML/System/Vector2.hpp>

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>

#include "BehaviorState.h"
#include "IBuffStats.h"
#include "AIPlayerController.h"
#include "HumenPlayerController.h"

// TODO: перенести це кудись 
template <typename T>
int32_t TypeId() {
    static const char tag;
    return int32_t( reinterpret_cast<uintptr_t>(&tag) );
}

struct TStats {
	std::string objectName;
	std::string UI_Protorype;

    std::unordered_map<StatType, float> Stats{};
    
    std::unordered_map<std::string, TStats> additionalStats; // nested objects stats

	std::vector<int32_t> m_vBehaviorState{}; // id
	int32_t ControllerID = -1;
	bool haveHPbar = true;
};


//TODO : потім це перенести в дб
// default stats for all objects

const TStats GunChuck {
	.objectName = "Chuck",
	.UI_Protorype = "Chuck_1",
	.Stats = {
		{ StatType::PiercingPower,      1.f }, // hp 
		{ StatType::ProjectileSpeed,    450.f },
		{ StatType::ProjectileDamage,   50.f },
		{ StatType::RechargeTime,       450.f },
		{ StatType::FireRate,           50.f },
		{ StatType::OwnerID,            -1.f },
		{ StatType::RotationAngle,      0 },
	},
	.m_vBehaviorState = { TypeId<ProjectileBehaviorState>() },
	.ControllerID = TypeId<AIPlayerController>(),
    .haveHPbar = false,
};

const TStats GlobalObjectStats[] = {
    {   // id 0
        .objectName   = "Dust",
        .UI_Protorype = "Dust_1",
        .Stats = {
            { StatType::Health,             100.f },
            { StatType::HealthRegeneration, 0.5f  },
            { StatType::MovementSpeed,      150.f },
        },

        .m_vBehaviorState = { TypeId<FollowPlayerState>() },
		.ControllerID = TypeId<AIPlayerController>(),
    },
    {   // id 1
        .objectName   = "Ufo",
        .UI_Protorype = "Ufo_1",
        .Stats = {
            { StatType::Health,             100.f },
            { StatType::HealthRegeneration, 0.5f  },
            { StatType::MovementSpeed,      210.f },
            { StatType::RechargeTime,       0.3f },
        },
        .additionalStats = {
            {"Chuck", GunChuck}
        },
		.ControllerID = TypeId<HumenPlayerController>(),
    },
};


