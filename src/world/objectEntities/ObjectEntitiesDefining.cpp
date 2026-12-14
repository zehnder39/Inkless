#include "src/world/objectEntities/ObjectEntitiesDefining.hpp"
#include "src/data/DataIDs.hpp"

ChestEntity::ChestEntity(sf::Vector2i chunk, sf::Vector2i subChunk, TextureManager& textureMan)
	: ObjectEntity(chunk, subChunk) {
	texture = &textureMan.getTexture(static_cast<int>(Data::textures::objectEntities::ID::chest));
	textureScale = { 2.f, 2.f };
}

void ChestEntity::onBreak(Player& player) {}

void ChestEntity::onInteract() {}

