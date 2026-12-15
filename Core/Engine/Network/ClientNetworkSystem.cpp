#include "ClientNetworkSystem.h"
#include "World.h"
#include "PlayerCharacter.h"
#include "AICharacter.h"
#include "Projectile.h"
#include "CharacterFactory.h"
#include "ICharacterStats.h"
#include "FireCommand.h"
#include "EventBus.h"
#include "GameState.h"
#include "ClientEvents.h"

bool ClientNetworkSystem::Connect(const std::string& host, const uint16_t port) {

	auto bConnect_tcp = net::tcp_client<MsgTypes>::Connect(host, port);
	auto bStart_udp = net::udp_client<MsgTypes>::Start(host, port);
	return bConnect_tcp && bStart_udp;
}

void ClientNetworkSystem::Update() {

	net::ConnectionState current = GetTcpState();
	if( current != m_lastKnownTcpState ) {
		net::ConnectionState old = m_lastKnownTcpState;
		m_lastKnownTcpState = current;

		//if( m_onConnectionStateChanged ) m_onConnectionStateChanged(old, current);
	}

	if( !IsConnected() ) return;

	Update_TCP();
	Update_UDP();
}

void ClientNetworkSystem::Update_TCP() {
	auto& tcp_inComing = net::tcp_client<MsgTypes>::Incoming();

	while( !tcp_inComing.empty() ) {
			
		auto tcp_inMsg = !tcp_inComing.empty() ? tcp_inComing.pop_front().msg : net::message<MsgTypes>();

		switch( tcp_inMsg.header.id ) { 
		
		case( MsgTypes::S2C_ConnectionAccepted ) : {

			// поставити картинку що зєднання з сервером є

			tcp_inMsg >> m_iMyID;

			net::message<MsgTypes> udpRegisterMsg;
			udpRegisterMsg.header.id = MsgTypes::C2S_RegisterUdp;

			udpRegisterMsg << m_iMyID;
			net::udp_client<MsgTypes>::Send(udpRegisterMsg);
				
			std::cout << "S2C_ConnectionAccepted " << "\n";
			break;
		}

		case( MsgTypes::S2C_JoinAccepted ) : {

			//m_pSession->state = GameState::InGame;
			std::cout << "S2C_JoinAccepted " << "\n";

			m_mModelEvents.Publish<JoinAcceptedEvent>({});
			break;
		}

		case( MsgTypes::S2C_MatchState ) : {
			MatchState state;

			tcp_inMsg >> state;
			
			m_mModelEvents.Publish<MatchStateInf>( {state, m_iMyID} );
			break;
		}

		case( MsgTypes::S2C_AddPlayer ) : {
			std::unordered_map<uint32_t, PlayerDescription> PlayerRst;
			UnpackList(tcp_inMsg, PlayerRst);

			for(auto& [id, desc] : PlayerRst) {
				if(id==m_iMyID) continue;
				auto copyStat = GlobalObjectStats[1];
				copyStat.Stats[StatType::Health] = desc.HP;

				auto pl = CharacterFactory::Instance().CreateMapObject<PlayerCharacter>(GlobalObjectStats[1]);
				pl->SetID(id);
				pl->SetCoord(desc.m_vCoord);
			}

			break;
		}

		case(MsgTypes::S2C_AddProjectile): {
			ProjectileDescription desc;
			tcp_inMsg>>desc;
			// TODO find desc and get NestedStats
			auto copyStats = GunChuck;
			copyStats.Stats[StatType::OwnerID] = desc.OwnerID;

			auto projectile = CharacterFactory::Instance().CreateMapObject<Projectile>(copyStats);

			projectile->SetID(desc.ID);
			projectile->SetCoord(desc.m_vCoord);

			break;
		}

		} // switch
	} // while

}

void ClientNetworkSystem::Update_UDP() {
	auto& udp_inComing = net::udp_client<MsgTypes>::Incoming();

while( !udp_inComing.empty() ) {
			
	auto udp_inMsg = !udp_inComing.empty() ? udp_inComing.pop_front().msg : net::message<MsgTypes>();


	switch( udp_inMsg.header.id ) { 

	case MsgTypes::S2C_WorldSnapshot : {
		WorldSnapshot newSnapshot;

		//m_sWorldState.BotsRst.clear();
		//m_sWorldState.Projectiles.clear();
		//m_sWorldState.PlayerRst.clear();

		udp_inMsg >> newSnapshot.ServerTick;


		UnpackList(udp_inMsg, newSnapshot.WState.Projectiles);
		UnpackList(udp_inMsg, newSnapshot.WState.BotsRst);
		UnpackList(udp_inMsg, newSnapshot.WState.PlayerRst);

		auto& prst = newSnapshot.WState.PlayerRst;
		//if( !prst.empty() && prst.find(10000)->second.HP == 0 ) __debugbreak();

		m_snapshotBuffer.push_back(newSnapshot);

		if(m_snapshotBuffer.size() > MAX_BUFFER_SIZE) {
			m_snapshotBuffer.pop_front();
		}
		
		break;
	}

	} // switch
} // while

}

void ClientNetworkSystem::SendJoinRequest() {
	net::message<MsgTypes> msg;
	msg.header.id = MsgTypes::C2S_JoinRequest;

	PlayerDescription desc;
	desc.ID = m_iMyID;
	msg << desc;
	net::tcp_client<MsgTypes>::Send(msg);
}

void ClientNetworkSystem::SendPlayerState(std::shared_ptr<PlayerCharacter> player) {

	PlayerDescription outdata;
	outdata.ID = GetMyID();
	outdata.m_vCoord = player->GetStats()->GetCoord();
	//outdata.HP = player->HP();
 
	net::message<MsgTypes> msg;
	msg.header.id = MsgTypes::C2S_PlayerInput;
	msg << outdata;

	net::udp_client<MsgTypes>::Send(msg);
}

void ClientNetworkSystem::SendCommand(Command* comm) {
	if( auto* rawFireCommand = dynamic_cast<FireCommand*>(comm) ) {

		ProjectileDescription desc;
		auto pl = rawFireCommand->Object();

		desc.OwnerID = pl->GetStats()->GetID();
		desc.MousePos = rawFireCommand->GetMousePosition();
		desc.PlayerPos = pl->GetStats()->GetCoord();

		net::message<MsgTypes> msg;
		msg.header.id = MsgTypes::C2S_FireProjectile;
		msg << desc;
			
		net::tcp_client<MsgTypes>::Send(msg);
	}

}

void ClientNetworkSystem::UpdateInterpolation(float dt) {
if (m_snapshotBuffer.size() < 2) return;

    // 1. Оновлюємо внутрішній час клієнта
    // Ми хочемо показувати стан, який був 100мс тому
    m_fCurrentInterpolationTime += dt;

    // Встановлюємо цільовий тік для рендерингу
    // Наприклад: останній отриманий тік мінус затримка
    float targetTick = (float)m_snapshotBuffer.back().ServerTick - (m_fInterpolationDelay * 60.0f);

    // 2. Шукаємо два знімки, між якими потрапляє targetTick
    WorldSnapshot* pA = &m_snapshotBuffer[m_snapshotBuffer.size() - 2];
    WorldSnapshot* pB = &m_snapshotBuffer[m_snapshotBuffer.size() - 1];

    //for (size_t i = 0; i < m_snapshotBuffer.size() - 1; ++i) {
    //    if (targetTick >= m_snapshotBuffer[i].ServerTick && targetTick < m_snapshotBuffer[i+1].ServerTick) {
    //        pA = &m_snapshotBuffer[i];
    //        pB = &m_snapshotBuffer[i+1];
    //        break;
    //    }
    //}

    if (pA && pB) {
        // 3. Рахуємо коефіцієнт інтерполяції (t від 0 до 1)
        float t = (targetTick - (float)pA->ServerTick) / ((float)pB->ServerTick - (float)pA->ServerTick);

        // 4. Оновлюємо візуальні об'єкти
        InterpolateEntities(pA->WState, pB->WState, t);
    }
}

void ClientNetworkSystem::InterpolateEntities(const WorldState& stateA, const WorldState& stateB, float t) {

	WorldState worldState;

	for(auto& [id, botB] : stateB.BotsRst) {
		// Шукаємо цього ж бота в знімку A (минуле)

		if( !stateA.BotsRst.contains(id) ) continue;

		PlayerDescription newDesc;

		const auto& botA = stateA.BotsRst.at(id);

		// ЛЕРПИМО ПОЗИЦІЮ!
		sf::Vector2f interpolatedPos = botA.m_vCoord + t * (botB.m_vCoord - botA.m_vCoord);

		// Оновлюємо візуальний спрайт бота в грі

		newDesc.HP = botB.HP;
		newDesc.ID = id;
		newDesc.m_vCoord = interpolatedPos;
	
		worldState.BotsRst.insert( {id , newDesc} );
	}

	for(auto& [id, plB] : stateB.PlayerRst) {
		// Шукаємо цього ж бота в знімку A (минуле)

		if( !stateA.PlayerRst.contains(id) ) continue;

		PlayerDescription newDesc;

		const auto& plA = stateA.PlayerRst.at(id);

		// ЛЕРПИМО ПОЗИЦІЮ!
		sf::Vector2f interpolatedPos = plA.m_vCoord + t * (plB.m_vCoord - plA.m_vCoord);

		// Оновлюємо візуальний спрайт бота в грі

		newDesc.HP = plB.HP;
		newDesc.ID = id;
		newDesc.m_vCoord = interpolatedPos;
		if(plB.HP==0) {
			__debugbreak();
		}
	
		worldState.PlayerRst.insert( {id , newDesc} );
	}

	for(auto& [id, pjB] : stateB.Projectiles) {
		// Шукаємо цього ж бота в знімку A (минуле)

		if( !stateA.Projectiles.contains(id) ) continue;

		ProjectileDescription newDesc;

		const auto& pjA = stateA.Projectiles.at(id);

		// ЛЕРПИМО ПОЗИЦІЮ!
		sf::Vector2f interpolatedPos = pjA.m_vCoord + t * (pjB.m_vCoord - pjA.m_vCoord);

		// Оновлюємо візуальний спрайт бота в грі

		newDesc.OwnerID = pjB.OwnerID;
		newDesc.ID = id;
		newDesc.Angle = pjB.Angle;
		newDesc.m_vCoord = interpolatedPos;
	
		worldState.Projectiles.insert( {id , newDesc} );
	}

	WorldUpdate(worldState);
	
}

void ClientNetworkSystem::WorldUpdate(const WorldState& worldState) {
	//if(player==nullptr) return;a

	// === 1. Видаляємо об’єкти, яких нема в мапах  ===
	kill_if_not_in_worldstate( WAllObjects(), worldState, m_iMyID );

	kill_if_not_in_map( WAIPlayers(), worldState.BotsRst );
	kill_if_not_in_map( WProjectiles(), worldState.Projectiles );


	// === 2. Оновлюємо координати існуючих ===

	// Гравці
	for(auto& [id, st] : worldState.PlayerRst) {	

		auto it = std::find_if(WHumanPlayers().begin(), WHumanPlayers().end(),
			[&](const auto& o){ return o->GetStats()->GetID() == id; });

		if( it != WHumanPlayers().end() ) {

			(*it)->m_pStats->Apply( { .stat = StatType::Health, .type = ModifierType::Set, .value = (float)st.HP} );

			if(m_iMyID == id) continue;
			if(id == 0) __debugbreak();
			(*it)->SetCoord(st.m_vCoord);
		}
	}

	// Боти
	for (auto& [id, st] : worldState.BotsRst) {
		auto it = std::find_if(WAIPlayers().begin(), WAIPlayers().end(),
			[&](const auto& o){ return o->GetStats()->GetID() == id; });

		if (it != WAIPlayers().end())
		{
			(*it)->SetCoord(st.m_vCoord);
			(*it)->m_pStats->Apply( { .stat = StatType::Health, .type = ModifierType::Set, .value = (float)st.HP} );
		}
	}

	// пулі
	for (auto& [id, st] : worldState.Projectiles)
	{
		auto it = std::find_if(WProjectiles().begin(), WProjectiles().end(),
			[&](const auto& o){ return o->GetStats()->GetID() == id; });

		if(it != WProjectiles().end())
		{
			(*it)->SetCoord(st.m_vCoord);
			(*it)->m_pStats->Apply( { .stat = StatType::RotationAngle, .type = ModifierType::Set, .value = st.Angle} );
		}
	}


	// === 3. Створюємо ті, яких не було ===
	create_missing(
		WAIPlayers(),
		worldState.BotsRst,
		[&](int id, const auto& st){
			auto obj = CharacterFactory::Instance().CreateMapObject<AICharacter>(GlobalObjectStats[0]);
			obj->SetCoord(st.m_vCoord);
			obj->m_pStats->Apply( { .stat = StatType::Health, .type = ModifierType::Set, .value = (float)st.HP} );
			obj->SetID(st.ID);
			return obj;
		}
	);

	create_missing(
		WHumanPlayers(),
		worldState.PlayerRst,
		[&](int id, const auto& st){
			auto obj = CharacterFactory::Instance().CreateMapObject<PlayerCharacter>(GlobalObjectStats[1]);
			obj->SetCoord(st.m_vCoord);
			obj->SetID(st.ID);
			obj->m_pStats->Apply( { .stat = StatType::Health, .type = ModifierType::Set, .value = (float)st.HP} );
			return obj;
		},
		m_iMyID
	);

	create_missing(
		WProjectiles(),
		worldState.Projectiles,
		[&](int id, const auto& st){
			auto projectile = CharacterFactory::Instance().CreateMapObject<Projectile>(GunChuck);
			projectile->SetCoord(st.m_vCoord);
			projectile->SetID(st.ID);
			projectile->m_pStats->Apply( { .stat = StatType::RotationAngle, .type = ModifierType::Set, .value = st.Angle} );
			projectile->m_pStats->Apply( { .stat = StatType::OwnerID, .type = ModifierType::Set, .value = (float)st.OwnerID} );
			return projectile;
		}
	);

}