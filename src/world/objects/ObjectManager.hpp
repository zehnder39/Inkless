#pragma once

#include "src/world/objects/ObjectDef.hpp"

class ObjectManager {
	std::vector<ObjectDef> objects;
public:
	void registerObject(ObjectDef object);
	ObjectDef getObject(ObjectID id);

	ObjectManager();
};