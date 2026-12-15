#include <memory>
#include "CharacterFactory.h"

#include "World.h"
#include "ObjectStats.h"
#include "WorldView.h"

std::shared_ptr<IBehaviorState> CreateBehaviorById(uint64_t id) {
	if(id==TypeId<FollowPlayerState>()) return std::make_shared<FollowPlayerState>();
	else if(id==TypeId<ProjectileBehaviorState>()) return std::make_shared<ProjectileBehaviorState>();
	return nullptr;
}

std::unique_ptr<IPlayerController> MakeControllerById(uint64_t id, const std::vector<int32_t>& m_vBehaviorState) {

	if( id == TypeId<AIPlayerController>() ){ 
		auto ct = std::make_unique<AIPlayerController>();

		if( m_vBehaviorState.empty() ) return ct;

		for(auto& behaviorId : m_vBehaviorState) {

			if(auto behavior = CreateBehaviorById(behaviorId); behavior) {
				ct->AddBehavior(behavior);
			} else {
				std::cerr<<"Reflection error: behavior id not found! id: " << behaviorId << "\n";
			}
		}

		return ct;

	} else if( id == TypeId<HumenPlayerController>() ) {
		return std::make_unique<HumenPlayerController>();
	}

	return nullptr;
}

IWorldView* GetWorldViewByName(const std::string& name) {
	auto RFobjects = reflection::Ref.m_xUI_Objects;

	auto it = std::find_if(RFobjects.begin(), RFobjects.end(),
		[&](const auto& p) { return p.second == name; });

	if(it!=RFobjects.end()) {
		if(IWorldView* uiElem = reinterpret_cast<IWorldView*>(it->first); uiElem) {
			return uiElem;
		} else{
			std::cerr<<"Reflection error: object is not a UIElement!\n";
		}
	}
	return nullptr;
}

std::shared_ptr<StaticObject> CharacterFactory::DoCreateMapObject(std::shared_ptr<StaticObject> object, const TStats& stats) {
	
	std::unique_ptr<ObjectStats> objectStats = std::make_unique<ObjectStats>(stats);
	object->AddStats(std::move(objectStats));
	

	std::unique_ptr<IObjectUI> objectUI = std::make_unique<IObjectUI>(object->GetStats());

	if( auto* uiElem = GetWorldViewByName(stats.UI_Protorype); uiElem ) {
		objectUI->AddUI( UIType::Body, uiElem->Clone() );
	}

	if( stats.haveHPbar ) objectUI->AddHPLabel();

	object->AddUIObject(std::move(objectUI));

	if(auto cID = stats.ControllerID; cID != -1) {
		
		object->SetController( std::move(MakeControllerById(cID, stats.m_vBehaviorState)) ); // ACHTUNG controller deleted after
	}

	W().RegisterObject(object);

	return object;
}
