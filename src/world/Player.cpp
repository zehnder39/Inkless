#include "src/world/Player.hpp"
#include "src/core/Input.hpp"
#include "src/data/TextureManager.hpp"
#include "src/data/DataIDs.hpp"
#include "src/utils/Constants.hpp"

Player::Player(sf::Vector2f pos) {
	position = pos;
}

void Player::handleInput(InputManager& input) {
	if (input.isActionActive(Action::moveDown))  position.y += 5.f;
	if (input.isActionActive(Action::moveUp))	 position.y -= 5.f;
	if (input.isActionActive(Action::moveRight)) position.x += 5.f;
	if (input.isActionActive(Action::moveLeft))	 position.x -= 5.f;
}

void Player::draw(sf::RenderWindow& window, TextureManager& textures) {
	sf::Texture texture = textures.getTexture(static_cast<int>(Data::textures::player::ID::squid_player));
	sf::Sprite sprite(texture);
	sprite.setPosition(position);
	window.draw(sprite);
}

sf::Vector2i Player::getChunk() {
	int chunkSize = Constants::World::cellSize * Constants::World::chunkSize;
	return { static_cast<int>(floor(static_cast<float>(position.x) / chunkSize)), static_cast<int>(floor(static_cast<float>(position.y) / chunkSize)) };
}