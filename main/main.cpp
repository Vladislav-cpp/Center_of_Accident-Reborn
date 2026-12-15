#include "ReflectionLib.hpp"
#include "UIElement.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include "Config.h"
#include "Utility.hpp"
#include <SFML/System/Vector2.hpp>
#include "CharacterFactory.h"
#include "ICharacterStats.h"
#define CUTE_C2_IMPLEMENTATION
#include "cute_c2.h"
#include "UIType.h"
#include "Utility.h"

void register_basic_type_parsers() {
    reflection::Ref.register_type_parser<sf::Vector2i>([](void* ptr, const std::vector<std::string>& v){
        if(v.size() >= 2) *static_cast<sf::Vector2i*>(ptr) = { std::stoi(v[0]), std::stoi(v[1]) };
    });

    reflection::Ref.register_type_parser<sf::Vector2f>([](void* ptr, const std::vector<std::string>& v){
        if(v.size() >= 2) *static_cast<sf::Vector2f*>(ptr) = { std::stof(v[0]), std::stof(v[1]) };
    });

    reflection::Ref.register_type_parser<UIType>([](void* ptr, const std::vector<std::string>& v){
        *static_cast<UIType*>(ptr) = UITypeFromString(v[0]) ;
    });

    reflection::Ref.register_type_parser<UIState>([](void* ptr, const std::vector<std::string>& v){
        *static_cast<UIState*>(ptr) = UIStateFromString(v[0]) ;
    });
}

//#include "ClientGame.h"
#include "ServerGame.h"
#include "ClientApplication.h"

int main() {

    //c2Circle c1 = { {0, 0}, 10 };
    //c2Circle c2 = { {5, 0}, 10 };

    //int result = c2CircletoCircle(c1, c2); // 1 = перетинаються
    //std::cout << "Collision: " << result << std::endl;

    UIElement::technical_work();
    IWorldView::technical_work();
    Config::technical_work();

    reflection::register_type<sf::Vector2f>({}, {}, {});
    reflection::register_type<sf::Vector2i>({}, {}, {});
    reflection::register_type<UIState>({}, {}, {});
    reflection::register_type<UIType>({}, {}, {});
    register_basic_type_parsers();


    auto path = utility::GetExecutablePath();
    std::cout << path << std::endl;
    reflection::Ref.build_objects_from_xml( path + "/Resources/Config/UIConfig.xml");

    //std::cout << reflection::get_type_id<int>()    << " " <<     
    //reflection::get_type_id<float>()               << " " <<
    //reflection::get_type_id<std::string>()         << " " <<
    //reflection::get_type_id<double>()              << " " <<
    //reflection::get_type_id<sf::Vector2i>()        << " " <<
    //reflection::get_type_id<bool>()                << " " <<
    //reflection::get_type_id<sf::Vector2f>()                ;

    reflection::DataLoader loader;
    loader.load(path + "/Resources/Config/config.cfg");

    reflection::Type* cfgType = reflection::get_type<Config>();
    Config* cfg = static_cast<Config*>(reflection::createObjectFromData(cfgType, loader));

    std::cout << "WindowWidth = " << cfg->windowWidth << "\n";
    //auto& Cyber_Game = Game::Instance();

    std::cout << " Press 0 to log in as a client, or press any other key to log in as a server. " << "\n";


    int id = -1;
    std::cin >> id;
    //if(id == 0) Cyber_Game.RunClient();
    //else if(id == 1103) Cyber_Game.RunSingle();
    //else  Cyber_Game.RunServer();


    if(id == 0) {
        ClientApplication* cl = new ClientApplication();
        cl->Run();
    } else {
        ServerGame* sr = new ServerGame();
        sr->Run();
    }

    return 0;
}

// todo зробить іконку що крутиться і показує статус зєднання з сервером, далі зробити кнопку приєднання до сервера / офлайн
// розібратися з тим що є 2 config файла 
// розібратисьб з тим що є Engine а що є Systems
// UI - render треба малювати все якось по черзі
// +- такс по 1 відправляти створення/додавання гравців // також розібратись шо там по UDP передається але взагалі не юзається
// *- зробити щось з розширенням 
// Placement new
// короче в StaticObject розділити основного чарактера і його візуал зробити поінтер на якийсь UI а потом вже цей UI накручувать в CharacterFactory
// зробить щоб UIElement міг би мати свій власний ObjectStats і щоб він міг би підписуватись на зміни HP і таке інше
// дадоти в рендер 2 масиви один для UI а другий для всього іншого, і щоб UI малювався поверх всього
// кнопкі не перезавантажувати і створити відразу всі і міняти видимість
// case(MsgTypes::S2C_AddProjectile): там init треба додати всюди
// для куль зробити окреме видалення по пробивній силі