#include "Helpers.h"

float Random(float _min, float _max, uint32 _seed)
{
  //static std::random_device randomDevice;  //Will be used to obtain a seed for the random number engine
  static std::mt19937       eng(_seed); //Standard mersenne_twister_engine seeded with rd()
  std::uniform_real_distribution<> distr(_min, std::nextafter(_max, DBL_MAX)); //Define the range
  return static_cast<float>(distr(eng));
}

int32 Random(int32 _min, int32 _max, uint32 _seed)
{
  //static std::random_device randomDevice;  //Will be used to obtain a seed for the random number engine
  static std::mt19937       eng(_seed); //Standard mersenne_twister_engine seeded with rd()
  std::uniform_int_distribution<> distr(_min, _max); //Define the range
  return distr(eng);
}

Vector2 GetRandomPointInCircle(uint32 _radius, uint32 _seed)
{
  float theta = Random(0.0f, 1.0f, _seed) * 2 * PI;

  float r = _radius * sqrt(Random(0.0f, 1.0f, _seed));

  float x = r * cos(theta);
  float y = r * sin(theta);

  return { x, y };
}