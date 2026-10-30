#pragma once

#include <vector>
#include <tuple>
#include <SFML/Graphics.hpp>

class TextureManager {
	std::vector<sf::Texture> textures;
	std::vector<std::tuple<int, int, sf::Vector2i>> atlasRects;
	void loadTextures();
	void setRects(std::string_view path, int id);
public:
	const sf::Texture& getTexture(int id);
	const sf::Texture& getAtlas(int id);
	const std::tuple<int, sf::Vector2i> getRect(int id);
	TextureManager();
};