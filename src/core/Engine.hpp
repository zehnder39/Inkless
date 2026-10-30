#pragma once

#include <SFML/Graphics.hpp>
#include <ctime>

#include "src/core/Input.hpp"
#include "src/states/StateStack.hpp"
#include "src/data/TextureManager.hpp"
#include "src/world/objects/ObjectManager.hpp"

class Engine {
public:
	Engine();
	void run();

private:
	sf::RenderWindow window;
	InputManager input;
	StateStack states;
	TextureManager textures;
	ObjectManager objects;
	double accumulatedTime = 0;

	virtual void handleInput();
	virtual void update();
	virtual void draw();

};
