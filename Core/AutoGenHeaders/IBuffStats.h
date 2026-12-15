#pragma once

#include <string>
#include <vector>

enum class StatType {
    None,
	// player stats
    Health,
    HealthRegeneration,
    MovementSpeed,

    // Projectile
//ProjectileStartPos,
//ProjectileDirectionalPos,
    PiercingPower,
    ProjectileDamage,
    ProjectileSpeed,
    FireRate,
    RechargeTime,
	OwnerID,
	RotationAngle,
};

enum class ModifierType { 
    Set,
    Add,
    Sub,
    Mul,
    Div
};


struct StatModifier {
    StatType stat;
    ModifierType type;
    float value;
};

struct BuffDefinition {
    std::string id;
    std::string name;
    std::string description;

    float duration;

    std::vector<StatModifier> modifiers;
};

inline BuffDefinition speedBuff {
    .id = "speed_boost",
    .name = "Speed Boost",
    .description = "Increases movement speed",
    .duration = 15.0f,
    .modifiers = {
        { StatType::MovementSpeed, ModifierType::Mul, 1.3f }
    }
};