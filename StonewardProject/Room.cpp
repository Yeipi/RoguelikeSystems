#include "Room.h"

Room::Room(Vector2 _pos, uint32 _width, uint32 _height, sf::Color _color)
  : m_position(_pos), m_size({ _width, _height }), m_color(_color)
{
  FillTiles();
}

Room::Room(Vector2 _pos, Vector2u _size, sf::Color _color)
  : m_position(_pos), m_size(_size), m_color(_color)
{
  FillTiles();
}

void Room::SetPosition(Vector2 _position)
{
  m_position = _position;

  //Set each tile position based on size, centered around m_position.
  int32 tilesX = static_cast<int32>(m_size.x);
  int32 tilesY = static_cast<int32>(m_size.y);

  // Move existing tiles to new positions.
  for (int32 x = 0; x < tilesX; ++x)
  {
    for (int32 y = 0; y < tilesY; ++y)
    {
      int32 index = x * tilesY + y;
      Vector2 newPos = { m_position.x - (tilesX * m_tileSize.x) * 0.5f + x * m_tileSize.x,
                         m_position.y - (tilesY * m_tileSize.y) * 0.5f + y * m_tileSize.y };

      if (index < static_cast<int32>(m_tiles.size()))
      {
        m_tiles[index].setPosition(newPos);
      }
    }
  }

  // Update bounds.
  m_bounds.left = { m_position.x - (tilesX * m_tileSize.x) * 0.5f, 0.0f };
  m_bounds.top = { 0.0f, m_position.y - (tilesY * m_tileSize.y) * 0.5f };
  m_bounds.width = tilesX * m_tileSize.x;
  m_bounds.height = tilesY * m_tileSize.y;
}

void Room::SetColor(sf::Color _color)
{
  m_color = _color;
  sf::Color tileColor = sf::Color(m_color.r, m_color.g, m_color.b, 100);
  for (auto& tile : m_tiles)
  {
    tile.setOutlineColor(m_color);
    tile.setOutlineThickness(1.0f);
    tile.setFillColor(tileColor);
  }
}

void Room::FillTiles()
{
  m_tiles.clear();
  sf::Color tileColor = sf::Color(m_color.r, m_color.g, m_color.b, m_tileAlpha);
  for(uint32 i = 0; i < m_size.x * m_size.y; ++i)
  {
    sf::RectangleShape tile;
    tile.setSize(m_tileSize);
    tile.setFillColor(tileColor);
    tile.setOutlineColor(m_color);
    tile.setOutlineThickness(1.0f);
    m_tiles.push_back(tile);
  }
  SetPosition(m_position); // Position tiles correctly.
}
