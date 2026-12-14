#pragma once

#include <cstdint>
#include <SFML/Graphics.hpp>

#include "src/world/tickings/Ticking.hpp"

class Player;
struct RenderContext;

class ObjectEntity{
public:
	virtual void draw(RenderContext& renderContext);
	virtual void onBreak(Player& player) = 0;
	virtual void onInteract() = 0;

	ObjectEntity(sf::Vector2i chunk, sf::Vector2i subChunk) : chunk(chunk), subChunk(subChunk) {}
	
	~ObjectEntity() = default;

	uint8_t size = 1;
	bool solid = true;

protected:
	sf::Vector2i chunk;
	sf::Vector2i subChunk;

	const sf::Texture* texture;
	sf::Vector2f textureScale;

	uint16_t hardness = 0;
};