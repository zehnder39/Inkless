#pragma once

#include <unordered_map>
#include <functional>

#include "src/states/State.hpp"

enum class StateID {TitleScreen, WorldCreation, WorldLoading, InGame, Pause, Inventory};

class StateFactory {
	std::unordered_map<StateID, std::function<std::unique_ptr<State>()>> recipes;
public:
	void registerState(StateID id, std::function<std::unique_ptr<State>()> recipe);
	std::unique_ptr<State> create(StateID id) const;
};