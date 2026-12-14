#pragma once

#include <SFML/Graphics.hpp>

class InputManager;
struct RenderContext;
class ObjectManager;
struct DebugSettings;
class TextureManager;

class State {
public:
	virtual bool blockInput()  const { return false; }
	virtual bool blockUpdate() const { return false; }
	virtual bool blockDraw()   const { return false; }

	virtual ~State() = default;

	virtual void handleInput(InputManager& input, DebugSettings& debug) = 0;
	virtual void update(ObjectManager& objects, TextureManager& textures) = 0;
	virtual void draw(RenderContext& renderContext, ObjectManager& objects) = 0;
};