#pragma once

#include <SFML/Graphics.hpp>

#include "src/world/entities/Ticking.hpp"
#include "src/world/Chunk.hpp"

class ObjectEntity : public Ticking{
public:
	virtual void draw();
	virtual void update() override = 0;
	virtual void onBreak() = 0;
	virtual void onInteract() = 0;
	virtual void onPlace() = 0;

	~ObjectEntity() = default;
};