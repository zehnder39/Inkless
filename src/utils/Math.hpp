#pragma once

#include <cmath>
#include <stdint.h>
#include <tuple>

inline uint64_t packChunkCoord(int32_t x, int32_t y) {
    return (uint64_t(uint32_t(x)) << 32) | uint64_t(uint32_t(y));
}

inline void unpackChunkCoord(uint64_t key, int32_t& x, int32_t& y) {
    x = int32_t(uint32_t(key >> 32));
    y = int32_t(uint32_t(key & 0xFFFFFFFF));
}

inline uint8_t packSubChunkCoord(int8_t x, int8_t y) {
    return (uint8_t(uint8_t(x)) << 32) | uint8_t(uint8_t(y));
}

inline void unpackSubChunkCoord(uint8_t key, int8_t& x, int8_t& y) {
    x = int8_t(uint32_t(key >> 32));
    y = int8_t(uint32_t(key & 0xFFFFFFFF));
}

inline sf::Vector2f normalize(sf::Vector2f vect) {
    if (vect == sf::Vector2f(0.0, 0.0)) return vect;
    float norm = std::sqrt(vect.x * vect.x + vect.y * vect.y);
    sf::Vector2f out = {vect.x / norm, vect.y / norm};
    return out;
}

inline std::tuple<sf::Vector2i, sf::Vector2i> clampSubChunk(sf::Vector2i chunk, sf::Vector2i subChunk) {
    constexpr int chunkSize = Constants::World::chunkSize;

    // Helper for Floored Division (handles negative sub-coordinates)
    auto floorDiv = [](int a, int b) {
        return (a < 0) ? (a - b + 1) / b : a / b;
        };

    // Helper for Positive Modulo (always returns 0 <= result < b)
    auto positiveMod = [](int a, int b) {
        int mod = a % b;
        return (mod < 0) ? (mod + b) : mod;
        };

    sf::Vector2i nChunk = chunk + sf::Vector2i(
        floorDiv(subChunk.x, chunkSize),
        floorDiv(subChunk.y, chunkSize)
    );

    sf::Vector2i nSubChunk = {
        positiveMod(subChunk.x, chunkSize),
        positiveMod(subChunk.y, chunkSize)
    };

    return std::make_tuple(nChunk, nSubChunk);
}