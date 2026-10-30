#pragma once

#include <SFML/Graphics.hpp>

class InputManager;
class TextureManager;

class Player {
	sf::Vector2f position;

public:
	sf::Vector2f getPosition() { return position; }
	sf::Vector2i getChunk();

	Player(sf::Vector2f pos);

	void handleInput(InputManager& input);
	void draw(sf::RenderWindow& window, TextureManager& textures);
};