#include "Room.h"

Room::Room(Vector2 _pos, float _width, float _height, sf::Color _color)
  : m_position(_pos), m_size({ _width, _height }), m_color(_color)
{
  m_shape.setSize(m_size);
  m_shape.setPosition(m_position);
  m_shape.setFillColor(m_color);
  m_shape.setOrigin({ GetWidth() * 0.5f, GetHeight() * 0.5f });
}

Room::Room(Vector2 _pos, Vector2 _size, sf::Color _color)
  : m_position(_pos), m_size(_size), m_color(_color)
{
  m_shape.setSize(m_size);
  m_shape.setPosition(m_position);
  m_shape.setFillColor(m_color);
  m_shape.setOrigin({ GetWidth() * 0.5f, GetHeight() * 0.5f });
}
