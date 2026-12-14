#include <iostream>

#include "src/world/Chunk.hpp"

#include "src/utils/Constants.hpp"
#include "src/utils/Math.hpp"
#include "src/utils/VectorOperators.hpp"
#include "src/utils/RandomGenerator.hpp"

#include "src/data/DataIDs.hpp"
#include "src/core/RenderContext.hpp"
#include "src/world/objects/ObjectManager.hpp"
#include "src/world/objectEntities/ObjectEntitiesDefining.hpp"

Chunk::Chunk(int x, int y, RandomGenerator& random, ObjectManager& objectMan, TextureManager& textureMan) {
	position = { x, y };
	int chunkSize = Constants::World::chunkSize;
	ground.resize(chunkSize * chunkSize, -1);
	objects.resize(chunkSize * chunkSize, -1);
	objects.assign(chunkSize * chunkSize, static_cast<int>(ObjectID::empty));
	groundVertices.setPrimitiveType(sf::PrimitiveType::Triangles);
	groundVertices.resize(ground.size() * 6);

	for (int i = 0; i < ground.size(); i++) {
		sf::Vector2i cellPosition =  sf::Vector2i(x * chunkSize + i % chunkSize, y * chunkSize + i / chunkSize);

		generateGround(random, cellPosition, i);
	}
	populateChunk(random, objectMan, textureMan);
}

void Chunk::drawGround(RenderContext& renderContext) {
	if (groundAtlas == nullptr) {
		groundAtlas = &renderContext.textures.getAtlas(static_cast<int>(Data::atlas::ground::ground::grass1));
		for (uint32_t i = 0; i < ground.size(); i++) {
			addToGroundVertices(renderContext, i);
		}
	}
	if (renderContext.debug.showChunkBorders) {
		sf::RectangleShape border(sf::Vector2f(Constants::World::chunkSize * Constants::World::cellSize, Constants::World::chunkSize * Constants::World::cellSize));
		border.setPosition({ static_cast<float>(position.x * Constants::World::chunkSize * Constants::World::cellSize), static_cast<float>(position.y * Constants::World::chunkSize * Constants::World::cellSize) });
		border.setFillColor(sf::Color(0, 0, 0, 0));
		border.setOutlineColor(sf::Color(255, 0, 0));
		border.setOutlineThickness(1.f);
		renderContext.window.draw(border);
	}
	renderContext.window.draw(groundVertices, groundAtlas);
}

void Chunk::drawObjects(RenderContext& renderContext, ObjectManager& objectMan) {
	
	for (int32_t i = 0; i < objects.size(); i++) {
		int objectID = objects[i];
		if (objectID == static_cast<int>(ObjectID::filledSolid) && renderContext.debug.showObjectIDs) objectID = static_cast<int>(ObjectID::Gutter);
		if (objectID < -1) continue;
		if (objectID == static_cast<int>(ObjectID::ObjectEntity)) {
			uint8_t key = packSubChunkCoord(i % Constants::World::chunkSize, i / Constants::World::chunkSize);
			objectEntities[key]->draw(renderContext);
			continue;
		}
		ObjectDef object = objectMan.getObject(static_cast<ObjectID>(objectID));
		sf::Sprite sprite(renderContext.textures.getTexture(static_cast<int>(object.textureID)));
		sf::Vector2f pos = {
			static_cast<float>((position.x * Constants::World::chunkSize + i % Constants::World::chunkSize) * Constants::World::cellSize),
			static_cast<float>((position.y * Constants::World::chunkSize + i / Constants::World::chunkSize) * Constants::World::cellSize)
		};
		sprite.setPosition(pos);
		if (!renderContext.debug.showObjectIDs) sprite.setScale(object.textureScale);

		sf::Vector2f objectFootprint = sprite.getScale() * Constants::World::cellSize;
		float yOffset = objectFootprint.y - sprite.getGlobalBounds().size.y ;
		float xOffset = (objectFootprint.x - sprite.getGlobalBounds().size.x) / 2;
		sprite.move({ xOffset, yOffset });

		renderContext.window.draw(sprite);
	}
}

void Chunk::addToGroundVertices(RenderContext& renderContext, int id) {
	
	int textureID = ground[id];
	auto [textureSize, textureStart] = renderContext.textures.getRect(textureID);
	
	int chunkSize = Constants::World::chunkSize;
	int cellSize = Constants::World::cellSize;
	sf::Vector2f fPos = sf::Vector2f((position.x * chunkSize + id % chunkSize) * cellSize, (position.y * chunkSize + id / chunkSize) * cellSize);

	int startIndex = id * 6;

	groundVertices[startIndex + 0].position = fPos;
	groundVertices[startIndex + 1].position = fPos + sf::Vector2f(cellSize, 0);
	groundVertices[startIndex + 2].position = fPos + sf::Vector2f(0, cellSize);
	groundVertices[startIndex + 3].position = fPos + sf::Vector2f(cellSize, 0);
	groundVertices[startIndex + 4].position = fPos + sf::Vector2f(cellSize, cellSize);
	groundVertices[startIndex + 5].position = fPos + sf::Vector2f(0, cellSize);

	constexpr float inset = 0.02f;
	float u0 = textureStart.x + inset, v0 = textureStart.y + inset;
	float u1 = textureStart.x + textureSize - inset, v1 = textureStart.y + textureSize - inset;

	groundVertices[startIndex + 0].texCoords = { u0, v0 };
	groundVertices[startIndex + 1].texCoords = { u1, v0 };
	groundVertices[startIndex + 2].texCoords = { u0, v1 };
	groundVertices[startIndex + 3].texCoords = { u1, v0 };
	groundVertices[startIndex + 4].texCoords = { u1, v1 };
	groundVertices[startIndex + 5].texCoords = { u0, v1 };
}

void Chunk::generateGround(RandomGenerator& random, sf::Vector2i rPosition, int index) {

	float humidityLow = random.perlin(rPosition.x * 0.003f, rPosition.y * 0.003f, 0);
	float humidityHigh = random.perlin(rPosition.x * 0.06f, rPosition.y * 0.06f, 1);
	float humidity = (20 * humidityLow + humidityHigh) / 21.f;

	float temperatureLow = random.perlin(rPosition.x * 0.005f, rPosition.y * 0.005f, 2);
	float temperatureHigh = random.perlin(rPosition.x * 0.08f, rPosition.y * 0.08f, 3);
	float temperature = (20 * temperatureLow + temperatureHigh) / 21.f;

	int variant = random.getRandomInt(rPosition.x, rPosition.y, 1) % 10;

	if (humidity > 0.8f) ground[index] = static_cast<int>(Data::atlas::ground::ground::water);
	else if (humidity < 0.42f && temperature > 0.55f) {
		if (variant == 0) ground[index] = static_cast<int>(Data::atlas::ground::ground::sand2);
		else ground[index] = static_cast<int>(Data::atlas::ground::ground::sand1);
	}
	else if (humidity > 0.42f && temperature > 0.55f) {
		if (variant == 0) ground[index] = static_cast<int>(Data::atlas::ground::ground::grass2);
		else ground[index] = static_cast<int>(Data::atlas::ground::ground::grass1);
	}
	else if (humidity < 0.42f && temperature < 0.55f) {
		if (variant == 0) ground[index] = static_cast<int>(Data::atlas::ground::ground::gravel1);
		else ground[index] = static_cast<int>(Data::atlas::ground::ground::gravel2);
	}
	else  ground[index] = static_cast<int>(Data::atlas::ground::ground::dirt);
}

void Chunk::populateChunk(RandomGenerator& random, ObjectManager& objectMan, TextureManager& textureMan) {
	for (int cx = -1; cx < 2; cx++) {
		for (int cy = -1; cy < 2; cy++) {
			for (int index = 0; index < objects.size(); index++) {
				sf::Vector2i cellPosition = sf::Vector2i( index % Constants::World::chunkSize, index / Constants::World::chunkSize) + (position + sf::Vector2i(cx, cy))* Constants::World::chunkSize;
				bool obj = random.getRandomInt(cellPosition.x, cellPosition.y, 1) % 100 == 0;
				if (obj) {
					sf::Vector2i cPosition = position + sf::Vector2i(cx, cy);
					sf::Vector2i subPosition = { index % Constants::World::chunkSize, index / Constants::World::chunkSize };
					bool tree = random.getRandomInt(cellPosition.x, cellPosition.y, 2) % 2 == 0;
					bool chest = random.getRandomInt(cellPosition.x, cellPosition.y, 3) % 3 == 0;
					if (tree) softPlaceObject(cPosition, subPosition, ObjectID::Tree, objectMan);
					else if (chest) softPlaceObject(cPosition, subPosition, std::make_unique<ChestEntity>(cPosition, subPosition, textureMan));
					else softPlaceObject(cPosition, subPosition, ObjectID::Rock, objectMan);
				}
			}
		}
	}
}

bool Chunk::softPlaceObject(sf::Vector2i chunkPosition, sf::Vector2i subPosition, ObjectID id, ObjectManager& objectMan) {
	ObjectDef object = objectMan.getObject(id);
	for (int x = 0; x < object.size; x++) {
		for (int y = 0; y < object.size; y++) {
			auto [nChunkPosition, nSubPosition] = clampSubChunk(chunkPosition, subPosition + sf::Vector2i(x, y));
			int index = nSubPosition.x + nSubPosition.y * Constants::World::chunkSize;
			if (nChunkPosition == position && objects[index] != static_cast<int>(ObjectID::empty)) {
				if (chunkPosition.x < 0 && chunkPosition.y < 0) std::cout << "Failed to place" << std::endl;
				return false;
			}
		}
	}
	bool crossedChunk = false;
	for (int x = 0; x < object.size; x++) {
		for (int y = 0; y < object.size; y++) {
			ObjectID wID;
			if (x == 0 && y == 0) wID = id;
			else if (object.solid) wID = ObjectID::filledSolid;
			else wID = ObjectID::filledNotSolid;

			auto [nChunkPosition, nSubPosition] = clampSubChunk(chunkPosition, subPosition + sf::Vector2i(x, y));
			if (nChunkPosition != position) crossedChunk = true;
			else {
				int index = nSubPosition.x + nSubPosition.y * Constants::World::chunkSize;
				objects[index] = static_cast<int>(wID);
			}
		}
	}
	return crossedChunk;
}

bool Chunk::softPlaceObject(sf::Vector2i chunkPosition, sf::Vector2i subPosition, std::unique_ptr<ObjectEntity> object) {
	for (int x = 0; x < object->size; x++) {
		for (int y = 0; y < object->size; y++) {
			auto [nChunkPosition, nSubPosition] = clampSubChunk(chunkPosition, subPosition + sf::Vector2i(x, y));
			int index = nSubPosition.x + nSubPosition.y * Constants::World::chunkSize;
			if (nChunkPosition == position && objects[index] != static_cast<int>(ObjectID::empty)) {
				if (chunkPosition.x < 0 && chunkPosition.y < 0) std::cout << "Failed to place" << std::endl;
				return false;
			}
		}
	}
	bool crossedChunk = false;
	for (int x = 0; x < object->size; x++) {
		for (int y = 0; y < object->size; y++) {
			ObjectID wID;
			if (x == 0 && y == 0) wID = ObjectID::ObjectEntity;
			else if (object->solid) wID = ObjectID::filledSolid;
			else wID = ObjectID::filledNotSolid;

			auto [nChunkPosition, nSubPosition] = clampSubChunk(chunkPosition, subPosition + sf::Vector2i(x, y));
			if (nChunkPosition != position) crossedChunk = true;
			else {
				int index = nSubPosition.x + nSubPosition.y * Constants::World::chunkSize;
				objects[index] = static_cast<int>(wID);
			}
		}
	}
	objectEntities[packSubChunkCoord(subPosition.x, subPosition.y)] = std::move(object);
	return crossedChunk;
}