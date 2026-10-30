#pragma once

#include <string>
#include <functional>

class Player;

enum class ItemID {
	stone
 };

struct ItemDef {
	int TextureID;
	std::string name;
	std::string descritpion;
	int stackSize;

	std::function<void(Player&)> onUse;
};