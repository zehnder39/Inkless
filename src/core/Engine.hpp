#pragma once

#include <SFML/Graphics.hpp>
#include <ctime>

#include "src/core/Input.hpp"
#include "src/states/StateStack.hpp"
#include "src/world/objects/ObjectManager.hpp"
#include "src/core/RenderContext.hpp"

class Engine {
public:
	Engine();
	void run();

private:
	sf::RenderWindow window;
	DebugSettings debugSettings;
	TextureManager textures;
	RenderContext renderContext;
	InputManager input;
	StateStack states;
	ObjectManager objects;
	double accumulatedTime = 0;

	virtual void handleInput();
	virtual void update();
	virtual void draw();

};
