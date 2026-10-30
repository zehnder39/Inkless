#pragma once

#include <SFML/Graphics.hpp>

class InputManager;
class TextureManager;
class ObjectManager;

class State {
public:
	virtual bool blockInput()  const { return false; }
	virtual bool blockUpdate() const { return false; }
	virtual bool blockDraw()   const { return false; }

	virtual ~State() = default;

	virtual void handleInput(InputManager& input) = 0;
	virtual void update(ObjectManager& objects) = 0;
	virtual void draw(sf::RenderWindow& window, TextureManager& textures, ObjectManager& objects) = 0;
};