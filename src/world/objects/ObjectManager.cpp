#include "src/world/objects/ObjectManager.hpp"
#include "src/world/objects/ObjectRegistering.hpp"

void ObjectManager::registerObject(ObjectDef object) {
	objects.push_back(object);
}

ObjectDef ObjectManager::getObject(ObjectID id)
{
	return objects[static_cast<int>(id)];
}

ObjectManager::ObjectManager() {
	registerAllObjects(*this);
}