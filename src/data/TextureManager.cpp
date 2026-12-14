#include <iostream>
#include <fstream>

#include "src/data/TextureManager.hpp"
#include "src/data/DataPaths.hpp"

TextureManager::TextureManager() {
	loadTextures();
}

void TextureManager::loadTextures() {
	for (uint32_t i = 0; i < resourcePaths.size(); i++) {
		sf::Texture texture;
		std::string_view path = resourcePaths[i];
		if (texture.loadFromFile(path)) textures.push_back(texture);
		else std::cout << "Couldn't load file: " << path << std::endl;
		if (path.find("atlas") != std::string::npos) {
			textures.back().setSmooth(false);
			textures.back().generateMipmap();
			setRects(path, i);
		}
	}
}

const sf::Texture& TextureManager::getTexture(int id) {
	return textures[id];
}

void TextureManager::setRects(std::string_view path, int id) {
	int dot = path.find_last_of('.');
	std::string metaPath = std::string(path.substr(0, dot));
	metaPath = metaPath + std::string(".atlasmeta");
	std::ifstream metaFile(metaPath);
	if (!metaFile.is_open()) {
		std::cerr << "Failed to open metadata file: " << metaPath << '\n';
		return;
	}

	int textureSize = 0;

	std::string line;
	while (std::getline(metaFile, line)) {
		if (line.empty() || line[0] == '#') continue;

		size_t delimiterPos = line.find('=');
		if (delimiterPos != std::string::npos) {
			if (line.substr(0, delimiterPos) == "textureSize") {
				textureSize = stoi(line.substr(delimiterPos + 1));
				break;
			}
		}
	}
	if (textureSize == 0) std::cerr << "MetaData file did not have textureSize: " << metaPath << '\n';

	sf::Texture texture = textures[id];
	int numRects = texture.getSize().x * texture.getSize().y / (textureSize * textureSize);
	for (int i = 0; i < numRects; i++) {
		int row = i / (texture.getSize().x / textureSize);
		int col = i % (texture.getSize().x / textureSize);
		std::tuple<int, int, sf::Vector2i> rect;
		get<0>(rect) = id;
		get<1>(rect) = textureSize;
		get<2>(rect) = sf::Vector2i(col * textureSize, row * textureSize);
		atlasRects.push_back(rect);
	}

}

const sf::Texture& TextureManager::getAtlas(int id) {
	auto [atlasID, textureSize, rectPos] = atlasRects[id];
	return textures[atlasID];
}

const std::tuple<int, sf::Vector2i> TextureManager::getRect(int id) {
	auto [atlasID, textureSize, rectPos] = atlasRects[id];
	return std::make_tuple(textureSize, rectPos);
}