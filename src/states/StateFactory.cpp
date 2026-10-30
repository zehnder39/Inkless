#include "src/states/StateFactory.hpp"
#include "src/states/State.hpp"

void StateFactory::registerState(StateID id, std::function<std::unique_ptr<State>()> recipe) {
	recipes[id] = move(recipe);
}

std::unique_ptr<State> StateFactory::create(StateID id) const {
	return recipes.at(id)();
}