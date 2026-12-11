#pragma once

#include <pybind11/pybind11.h>

#include "World.h"
#include "StaticObject.h"
#include "Projectile.h"
#include "AICharacter.h"
#include "PlayerCharacter.h"
#include "IBuffStats.h"

namespace py = pybind11;

PYBIND11_MODULE(game, m) {

    py::class_<World>(m, "World")
        .def_readonly("projectiles", &World::projectiles)
        .def_readonly("aiPlayers", &World::aiPlayers)
        .def_readonly("humanPlayers", &World::humanPlayers)
        .def_readonly("allObjects", &World::allObjects);

    m.def("get_world", []() -> World& {
        return W();
    }, py::return_value_policy::reference);

    py::class_<BuffDefinition>(m, "BuffDefinition")
        .def(py::init<>())
        .def_readwrite("id", &BuffDefinition::id)
        .def_readwrite("name", &BuffDefinition::name)
        .def_readwrite("description", &BuffDefinition::description)
        .def_readwrite("duration", &BuffDefinition::duration)
        .def_readwrite("modifiers", &BuffDefinition::modifiers);

}