#pragma once

#include "ImplSingleton.h"
#include "ICharacterStats.h"
#include "PlayerCharacter.h"
#include <memory>


class CharacterFactory : public ImplSingleton<CharacterFactory> {
	friend class ImplSingleton<CharacterFactory>;
	public:
	
	template<typename MapObject>
	std::shared_ptr<MapObject> CreateMapObject(const TStats& stats) {
		auto Object = std::make_shared<MapObject>();

		DoCreateMapObject( Object, stats);
		return Object;
	}

	private:	
	std::shared_ptr<StaticObject> DoCreateMapObject(std::shared_ptr<StaticObject> ob, const TStats& stats);

};

