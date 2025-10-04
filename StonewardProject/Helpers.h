#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <random>

// Define some commonly used types.
template <typename T>
using ShrdPtr = std::shared_ptr<T>;
using int32 = int32_t;
using uint32 = uint32_t;
using uint8 = uint8_t;
using Vector2 = sf::Vector2f;

// Define constant variables.
constexpr float PI = 3.141592f;

float Random(float _min, float _max);

int32 Random(int32 _min, int32 _max);

Vector2 GetRandomPointInCircle(uint32 _radius);