#include <random>

#include "src/utils/RandomGenerator.hpp"


float RandomGenerator::Lerp(float a, float b, float t) {
	return a + t * (b - a);
}

sf::Vector2f RandomGenerator::randomVector2f(int x, int y, int salt) {
	uint32_t hash = seed;
	hash ^= static_cast<uint32_t>(x) * 0x1f1f1f1f;
	hash ^= static_cast<uint32_t>(y) * 0x7f4a7c15;
	hash ^= static_cast<uint32_t>(salt) * 0x9e3779b9;

	hash ^= hash >> 16;
	hash *= 0x85ebca6b;
	hash ^= hash >> 13;

	// 2. Normalize 32-bit uint to float range [0.0, 1.0]
	float normalizedHash = static_cast<float>(hash) / 4294967295.0f;

	// 3. Convert to an angle between 0 and 2*PI radians
	float angle = normalizedHash * 6.28318530718f;

	// 4. Return unit vector of length 1.0 pointing in a full 360-degree direction
	return { std::cos(angle), std::sin(angle) };
}

float RandomGenerator::perlin(float x, float y, int salt) {
	int x0 = floor(x);
	int y0 = floor(y);

	int x1 = x0 + 1;
	int y1 = y0 + 1;

	float xf = x - x0;
	float yf = y - y0;

	//gradiants
	sf::Vector2f topLeftVal = randomVector2f(x0, y0, salt);
	sf::Vector2f botLeftVal = randomVector2f(x0, y1, salt);
	sf::Vector2f topRightVal = randomVector2f(x1, y0, salt);
	sf::Vector2f botRightVal = randomVector2f(x1, y1, salt);

	//distances
	sf::Vector2f topLeftDist = { xf, yf };
	sf::Vector2f botLeftDist = { xf, yf - 1.f };
	sf::Vector2f topRightDist = { xf - 1.f, yf };
	sf::Vector2f botRightDist = { xf - 1.f, yf - 1.f };

	float topLeftDot = topLeftVal.dot(topLeftDist);
	float botLeftDot = botLeftVal.dot(botLeftDist);
	float topRightDot = topRightVal.dot(topRightDist);
	float botRightDot = botRightVal.dot(botRightDist);

	float u = ((6 * xf - 15) * xf + 10) * xf * xf * xf;
	float v = ((6 * yf - 15) * yf + 10) * yf * yf * yf;

	return std::clamp(Lerp(
		Lerp(topLeftDot, botLeftDot, v),
		Lerp(topRightDot, botRightDot, v),
		u
	) * 0.70710678118f + 0.5f, -2.f, 2.f);
	
}
