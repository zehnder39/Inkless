#include "src/states/StateStack.hpp"
#include "src/core/Input.hpp"
#include "src/states/StateRegistering.hpp"
#include "src/core/RenderContext.hpp"
#include "src/world/objects/ObjectManager.hpp"

	StateStack::StateStack()
		:
		factory()
	{
		registerAllStates(factory);
	}

void StateStack::handleInput(InputManager& input, DebugSettings& debugSettings) {
	for (int i = stack.size() - 1; i >= 0; i--) {
		State& state = *stack[i];
		state.handleInput(input, debugSettings);

		if (state.blockInput()) return;
	}
}

void StateStack::update(ObjectManager& objects, TextureManager& textures) {
	for (int i = stack.size() - 1; i >= 0; i--) {
		State& state = *stack[i];
		state.update(objects, textures);
		
		if (state.blockUpdate()) return;
	}
	handleStateRequests();
}

void StateStack::draw(RenderContext& renderContext, ObjectManager& objects) {
	int start = stack.size() - 1;

	if (start < 0) return;

	while (!stack[start]->blockDraw()) { start--; }
	for (uint32_t i = start; i < stack.size(); i++) {
		stack[i]->draw(renderContext, objects);
	}
}

void StateStack::handleStateRequests() {
	for (int id : pendingRequests) {
		if (id == -1) stack.pop_back();
		else stack.push_back(factory.create(static_cast<StateID>(id)));
	}
	pendingRequests.clear();
}

void StateStack::requestStatePop() {
	if (pendingRequests.empty()) pendingRequests.push_back(-1);
	else pendingRequests.pop_back();
}

void StateStack::requestNewState(StateID id) {
	pendingRequests.push_back(static_cast<int>(id));
}