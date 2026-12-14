#include "src/world/objects/ObjectDef.hpp"
#include "src/world/objects/ObjectManager.hpp"
#include "src/world/items/ItemDef.hpp"
#include "src/world/objects/ObjectRegistering.hpp"

void registerAllObjects(ObjectManager& manager)
{
	manager.registerObject({
		.textureID = static_cast<int>(Data::textures::objects::ID::rock),
		.textureScale = { 2.f, 2.f },
		.size = 2,
		.solid = true,
		.breakable = true,
		.hardness = 90,
		.droppedItems = {static_cast<int>(ItemID::stone)},
		.droppedQuantityMinMax = {{30, 50}}
		});
	manager.registerObject({
		.textureID = static_cast<int>(Data::textures::objects::gutter::ID::gutter_point),
		.textureScale = { 1.f, 1.f },
		.size = 1,
		.solid = false,
		.breakable = true,
		.hardness = 50,
		.droppedItems = {static_cast<int>(ItemID::stone)},
		.droppedQuantityMinMax = {{5, 10}}
		});
	manager.registerObject({
		.textureID = static_cast<int>(Data::textures::objects::ID::tree),
		.textureScale = { 2.f, 2.f },
		.size = 2,
		.solid = true,
		.breakable = true,
		.hardness = 70,
		.droppedItems = {},
		.droppedQuantityMinMax = {}
		});
}

