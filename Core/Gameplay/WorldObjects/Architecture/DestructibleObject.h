#pragma once

#include "StaticObject.h"
#include "HPLabel.h"

class DestructibleObject : public StaticObject {
	using HpCallback = std::function<void(int)>;

	public:
	virtual ~DestructibleObject() = default;
	DestructibleObject() = default;

	public:
	virtual void ApplyDamage(float damage);
};

