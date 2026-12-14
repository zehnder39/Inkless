#pragma once

#include <SFML/Graphics.hpp>

#include "src/states/State.hpp"
#include "src/states/StateFactory.hpp"

class InputManager;
struct DebugSettings;
class ObjectManager;
class TextureManager;

class StateStack {
	std::vector<std::unique_ptr<State>> stack = {};
	StateFactory factory;

	std::vector<int> pendingRequests;

	void handleStateRequests();

public:
	void handleInput(InputManager& input, DebugSettings& debugSettings);
	void update(ObjectManager& objects, TextureManager& textures);
	void draw(RenderContext& renderContext, ObjectManager& objects);

	void requestNewState(StateID id);
	void requestStatePop();

	StateStack();
};