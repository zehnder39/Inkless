#pragma once

#include <SFML/Graphics.hpp>

#include "src/states/State.hpp"
#include "src/states/StateFactory.hpp"

class InputManager;
class TexturManager;
class ObjectManager;

class StateStack {
	std::vector<std::unique_ptr<State>> stack = {};
	StateFactory factory;

	std::vector<int> pendingRequests;

	void handleStateRequests();

public:
	void handleInput(InputManager& input);
	void update(ObjectManager& objects);
	void draw(sf::RenderWindow& window, TextureManager& textures, ObjectManager& objects);

	void requestNewState(StateID id);
	void requestStatePop();

	StateStack();
};