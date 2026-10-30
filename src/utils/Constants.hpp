#pragma once
#include <SFML/Graphics.hpp>

namespace Constants {
	namespace Ui {
		inline constexpr sf::Color buttonColor1 = sf::Color(200, 200, 200);
		inline constexpr sf::Color buttonColor2 = sf::Color(80, 80, 80);
		inline constexpr sf::Color placeholderTextColor = sf::Color(100, 100, 100);
	}

	namespace Window {
		inline constexpr int maxFps = 60;
		inline constexpr bool VSinc = true;
	}

	namespace World {
		inline constexpr int chunkSize = 16;
		inline constexpr int cellSize = 32;

	}
}