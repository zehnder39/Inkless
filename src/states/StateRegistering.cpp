#include "src/states/StateFactory.hpp"
#include "src/states/StateRegistering.hpp"

#include "src/states/InGameState.hpp"

void registerAllStates(StateFactory& factory) {
	factory.registerState(StateID::InGame, [] { return std::make_unique<InGameState>(); });
}