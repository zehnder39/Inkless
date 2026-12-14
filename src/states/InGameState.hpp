#pragma once

#include <vector>
#include <unordered_map>
#include <tuple>

#include "src/states/State.hpp"
#include "src/world/Player.hpp"
#include "src/world/Chunk.hpp"
#include "src/world/tickings/Ticking.hpp"
#include "src/utils/RandomGenerator.hpp"


class InGameState : public State {
public:
	bool blockInput()  const override { return true; }
	bool blockUpdate() const override { return true; }
	bool blockDraw()   const override { return true; }

	Player player;

	void handleInput(InputManager& input, DebugSettings& debug) override;
	void update(ObjectManager& objects, TextureManager& textureMan) override;
	void draw(RenderContext& renderContext , ObjectManager& objects) override;

	RandomGenerator random;

	explicit InGameState();

private:
	float zoom = 1.f;

	std::tuple<sf::Vector2i, sf::Vector2i> getRenderingBounds();

	void setWindowView(sf::RenderWindow& window);

	std::unordered_map<uint64_t, Chunk> loadedChunks;
	std::vector<Chunk*> visibleChunks;

	std::vector<std::unique_ptr<Ticking>> tickings;
};