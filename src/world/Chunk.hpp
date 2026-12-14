#pragma once

#include <vector>
#include <unordered_map>

#include "src/world/objectEntities/ObjectEntity.hpp"
#include "src/world/objects/ObjectDef.hpp"

struct RenderContext;
class RandomGenerator;
class ObjectManager;

class Chunk {
	std::vector<int> ground;
	std::vector<int> objects;
	std::unordered_map < uint8_t, std::unique_ptr<ObjectEntity >> objectEntities;

	sf::VertexArray groundVertices;
	const sf::Texture* groundAtlas = nullptr;

	sf::Vector2i position;

	void addToGroundVertices(RenderContext& renderContext, int id);
	void generateGround(RandomGenerator& random, sf::Vector2i position, int index);
	void populateChunk(RandomGenerator& random, ObjectManager& objectMan, TextureManager& textureMan);
	bool softPlaceObject(sf::Vector2i chunk, sf::Vector2i subChunk, ObjectID objectID, ObjectManager& objectMan);
	bool softPlaceObject(sf::Vector2i chunk, sf::Vector2i subChunk, std::unique_ptr<ObjectEntity> object);
public:
	Chunk(int x, int y, RandomGenerator& random, ObjectManager& objectMan, TextureManager& textureMan);
	
	void drawGround(RenderContext& renderContext);
	void drawObjects(RenderContext& renderContext, ObjectManager& ObjectMan);

};