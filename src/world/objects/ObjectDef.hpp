#pragma once

#include <SFML/Graphics.hpp>

#include "src/data/DataIDs.hpp"
#include "src/data/TextureManager.hpp"

enum class ObjectID { // Keep in the same order as registerAllObjects in ObjectRegistering.cpp
	filledSolid = -4,
	filledNotSolid = -3,
	empty = -2,
	ObjectEntity = -1,
	Rock,
	Gutter,
	Tree
};

struct ObjectDef {
	int textureID = static_cast<int>(Data::textures::ID::placeHolder);
	sf::Vector2f textureScale = { 1.f, 1.f };
	int size;
	bool solid;
	bool breakable;
	int hardness;
	std::vector<int> droppedItems;
	std::vector<sf::Vector2i> droppedQuantityMinMax;
};