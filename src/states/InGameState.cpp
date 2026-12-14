#include <iostream>

#include "src/states/InGameState.hpp"
#include "src/utils/Constants.hpp"
#include "src/utils/Math.hpp"
#include "src/core/Input.hpp"
#include "src/world/objects/ObjectManager.hpp"
#include "src/core/RenderContext.hpp"

InGameState::InGameState()
	:
	player({ 200.f, 200.f }),
	random(7890)
{

}

void InGameState::handleInput(InputManager& input, DebugSettings& debug) {
	player.handleInput(input);

	float zoomRate = 1.05;

	if (input.isActionActive(Action::zoomIn)) zoom *= zoomRate;
	if (input.isActionActive(Action::zoomOut)) zoom /= zoomRate;

	if (input.isActionTapped(Action::debug)) {
		std::cout << "Debug mode toggled" << std::endl;
		debug.showChunkBorders = !debug.showChunkBorders;
		debug.showObjectIDs = !debug.showObjectIDs;
	}
}

void InGameState::update(ObjectManager& objects, TextureManager& textureMan) {
	visibleChunks.clear();
	auto bounds = getRenderingBounds();
	//std::cout << "x bouds are: low= " << get<0>(bounds).x << ", high= " << get<1>(bounds).x << "|| y bouds are: low= " << get<0>(bounds).y << ", high= " << get<1>(bounds).y << std::endl;
	for (int x = get<0>(bounds).x; x <= get<1>(bounds).x; x++) {
		for (int y = get<0>(bounds).y; y <= get<1>(bounds).y; y++) {
			auto id = packChunkCoord(x, y);
			if (loadedChunks.find(id) == loadedChunks.end()) loadedChunks.insert({ id, Chunk(x, y, random, objects, textureMan) });
			visibleChunks.push_back(&loadedChunks.at(id));
		}
	}
}

void InGameState::draw(RenderContext& renderContext, ObjectManager& objects) {
	setWindowView(renderContext.window);
	for (uint32_t i = 0; i < visibleChunks.size(); i++) {
		visibleChunks[i]->drawGround(renderContext);
	}
	for (uint32_t i = 0; i < visibleChunks.size(); i++) {
		if (i == static_cast<uint32_t>(visibleChunks.size() / 2)) player.draw(renderContext);
		visibleChunks[i]->drawObjects(renderContext, objects);
	}
}

void InGameState::setWindowView(sf::RenderWindow& window) {
	sf::View view(player.getPosition(), sf::Vector2f(window.getSize()));
	view.zoom(1 / zoom);
	window.setView(view);
}

std::tuple<sf::Vector2i, sf::Vector2i> InGameState::getRenderingBounds() {
	sf::Vector2f windowSize = { 1920.f, 1080.f };
	float chunkSize = Constants::World::cellSize * Constants::World::chunkSize;
	sf::Vector2i renderDistance = sf::Vector2i(1 + ceil(windowSize.x / (chunkSize * zoom)), 1 + ceil(windowSize.y / (chunkSize * zoom)));
	//std::cout << "render distance: [" << renderDistance.x << "," << renderDistance.y << "]" << std::endl;

	std::tuple<sf::Vector2i, sf::Vector2i> out = { {1,1}, {1,1} };

	int low;
	int high;
	sf::Vector2f playerChunk = { player.getPosition().x / chunkSize, player.getPosition().y / chunkSize};

	if (renderDistance.x % 2 == 0) {
		low = ( - renderDistance.x / 2 ) + static_cast<int>(round(playerChunk.x));
		high = ( renderDistance.x / 2 ) + static_cast<int>(round(playerChunk.x));
	}
	else {
		low =  ( 1 - renderDistance.x ) / 2 + static_cast<int>(floor(playerChunk.x));
		high = ( renderDistance.x - 1 ) / 2 + static_cast<int>(floor(playerChunk.x));
	}
	get<0>(out).x = low;
	get<1>(out).x = high;
	if (renderDistance.y % 2 == 0) {
		low = (-renderDistance.y / 2) + static_cast<int>(round(playerChunk.y));
		high = (renderDistance.y / 2) + static_cast<int>(round(playerChunk.y));
	}
	else {
		low = (1 - renderDistance.y) / 2 + static_cast<int>(floor(playerChunk.y));
		high = (renderDistance.y - 1) / 2 + static_cast<int>(floor(playerChunk.y));
	}
	get<0>(out).y = low;
	get<1>(out).y = high;

	return out;
}