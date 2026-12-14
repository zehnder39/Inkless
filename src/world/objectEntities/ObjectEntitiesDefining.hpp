#pragma once

#include "src/world/objectEntities/ObjectEntity.hpp"
#include "src/data/TextureManager.hpp"

class Player;

class ChestEntity : public ObjectEntity {
public:
	virtual void onBreak(Player& player) override;
	virtual void onInteract() override;

	ChestEntity(sf::Vector2i chunk, sf::Vector2i subChunk, TextureManager& textureMan);

	~ChestEntity() = default;

	uint8_t size = 2;
private:
	uint16_t hardness = 50;
};