#pragma once
#include "Helpers.h"

class Room
{
public:

  Room() = delete;
  Room(Vector2 _pos, float _width, float _height, sf::Color _color);
  Room(Vector2 _pos, Vector2 _size, sf::Color _color);
  ~Room() = default;

  void Draw(ShrdPtr<sf::RenderWindow> _window)
  {
    _window->draw(m_shape);
  }

  //Setters
  void SetPosition(Vector2 _position)
  {
    m_position = _position;
    m_shape.setPosition(m_position);
  }

  void SetColor(sf::Color _color)
  {
    m_color = _color;
    m_shape.setFillColor(m_color);
  }

  void SetSize(float _width, float _height)
  {
    m_size = { _width, _height };
    m_shape.setSize(m_size);
    m_shape.setOrigin({ GetWidth() * 0.5f, GetHeight() * 0.5f });
  }

  //Getters
  Vector2 GetPosition() const { return m_position; }
  sf::Color GetColor() const { return m_color; }
  float GetWidth() const { return m_size.x; }
  float GetHeight() const { return m_size.y; }

  sf::RectangleShape GetShape() const { return m_shape; }

private:
  Vector2 m_position;
  Vector2 m_size;
  sf::Color m_color;
  sf::RectangleShape m_shape;
};
