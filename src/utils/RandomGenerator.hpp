#pragma once

#include <SFML/Graphics.hpp>

class RandomGenerator {
	int seed;

	float Lerp(float a, float b, float t);

	sf::Vector2f randomVector2f(int x, int y, int salt);
public:
	template <typename... Args>
	uint32_t getRandomInt(Args... args) const;
	float perlin(float x, float y, int salt);
	RandomGenerator(int seed) : seed(seed) {}
};

template <typename... Args>
uint32_t RandomGenerator::getRandomInt(Args... args) const {
	uint32_t hash = seed;

	// Lambda to mix a single value into the hash state
	auto mix = [&hash](auto arg) {
		uint32_t val = static_cast<uint32_t>(arg);
		hash ^= val * 0x9e3779b9u; // Knuth's multiplicative hash constant
		hash ^= hash >> 16;
		hash *= 0x85ebca6b;
		};

	// Fold expression: calls mix() for every argument in order
	(mix(args), ...);

	// Final avalanche mix step
	hash ^= hash >> 13;
	hash *= 0xc2b2ae35;
	hash ^= hash >> 16;

	return hash;
}