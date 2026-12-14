#include "src/world/objectEntities/ObjectEntity.hpp"
#include "src/core/RenderContext.hpp"

#include "src/utils/Constants.hpp"
#include "src/utils/VectorOperators.hpp"

void ObjectEntity::draw(RenderContext& renderContext) {
	sf::Vector2f position = sf::Vector2f(chunk * Constants::World::chunkSize + subChunk * Constants::World::cellSize);
	sf::Sprite sprite(*texture);
	sprite.setPosition(position);
	if (!renderContext.debug.showObjectIDs) sprite.setScale(textureScale);

	sf::Vector2f objectFootprint = sprite.getScale() * Constants::World::cellSize;
	float yOffset = objectFootprint.y - sprite.getGlobalBounds().size.y;
	float xOffset = (objectFootprint.x - sprite.getGlobalBounds().size.x) / 2;
	sprite.move({ xOffset, yOffset });

	renderContext.window.draw(sprite);
}