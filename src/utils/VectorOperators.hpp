#pragma once

#include <SFML/Graphics.hpp>

inline sf::Vector2i operator*(const sf::Vector2i& vec, int scalar) {
	return sf::Vector2i(vec.x * scalar, vec.y * scalar);
}

inline sf::Vector2f operator*(const sf::Vector2f& vec, int scalar) {
	return sf::Vector2f(vec.x * scalar, vec.y * scalar);
}

inline sf::Vector2f operator*(const sf::Vector2f& vec, float scalar) {
	return sf::Vector2f(vec.x * scalar, vec.y * scalar);
}

inline sf::Vector2f operator*(const sf::Vector2i& vec, float scalar) {
	return sf::Vector2f(vec.x * scalar, vec.y * scalar);
}