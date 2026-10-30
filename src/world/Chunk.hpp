#pragma once

#include <vector>
#include <unordered_map>

#include "src/world/entities/objectEntities/ObjectEntity.hpp"
#include "src/world/objects/ObjectDef.hpp"

class TextureManager;
class RandomGenerator;
class ObjectManager;

class Chunk {
	std::vector<int> ground;
	std::vector<int> objects;
	std::unordered_map<uint8_t, ObjectEntity&> objectEntities;

	sf::VertexArray groundVertices;
	const sf::Texture* groundAtlas = nullptr;

	sf::Vector2i position;

	void addToGroundVertices(TextureManager& textures, int id);
	void generateGround(RandomGenerator& random, sf::Vector2i position, int index);
	void populateChunk(RandomGenerator& random, ObjectManager& objectMan);
	bool softPlaceObject(sf::Vector2i chunk, sf::Vector2i subChunk, ObjectID objectID, ObjectManager& objectMan);
public:
	Chunk(int x, int y, RandomGenerator& random, ObjectManager& objectMan);
	
	void drawGround(sf::RenderWindow& window, TextureManager& textures);
	void drawObjects(sf::RenderWindow& window, TextureManager& textures, ObjectManager& ObjectMan);

};