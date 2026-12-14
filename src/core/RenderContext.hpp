#pragma once
#include "SFML/Graphics.hpp"
#include "src/data/TextureManager.hpp"


struct DebugSettings {
    bool showChunkBorders = false;
    bool showObjectIDs = false;
};

struct RenderContext {
    sf::RenderWindow& window;
    DebugSettings& debug;
    TextureManager& textures;
};