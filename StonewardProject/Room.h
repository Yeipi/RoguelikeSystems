#pragma once
#include "Helpers.h"

class Room
{
public:

  struct Bounds
  {
    Vector2 left;
    Vector2 top;
    float width;
    float height;
  };

  Room() = delete;
  Room(Vector2 _pos, uint32 _width, uint32 _height, sf::Color _color);
  Room(Vector2 _pos, Vector2u _size, sf::Color _color);
  ~Room() = default;

  void Draw(ShrdPtr<sf::RenderWindow> _window)
  {
    for (const auto& tile : m_tiles)
    {
      _window->draw(tile);
    }
  }

  //Setters
  void SetPosition(Vector2 _position);

  void SetColor(sf::Color _color);

  void SetSize(float _width, float _height)
  {
    m_size = { static_cast<unsigned int>(_width), static_cast<unsigned int>(_height) };
    
    FillTiles();
  }

  void SetTileSize(float _width, float _height)
  {
    m_tileSize = { _width, _height };
    FillTiles();
  }

  void SetTileSize(Vector2 _size)
  {
    m_tileSize = _size;
    FillTiles();
  }

  //Getters
  Vector2 GetPosition() const { return m_position; }
  sf::Color GetColor() const { return m_color; }
  Vector2 GetTileSize() const { return m_tileSize; }

  /*!
   * @brief Get the size of the room in tiles. 
   * X is number of tiles wide, Y is number of tiles high.
   *
   * @return Vector2u representing size in tiles. 
   */
   
  Vector2u GetSize() const { return m_size; }

protected:

  /*! 
   * @brief Fill the room with tiles based on size. 
   */
  void FillTiles();

  Vector2 m_position; // Center position of the room.
  Vector2u m_size;    // Size of the room in tiles. X is number of tiles wide, Y is number of tiles high.
  sf::Color m_color;  // Color of the room outline and tiles.
  Vector<sf::RectangleShape> m_tiles; // Tiles that make up the room.
  Vector2 m_tileSize = { 10.0f, 10.0f }; // Size of each tile in pixels.
  int32 m_tileAlpha = 50; // Alpha value for tile fill color.
  Bounds m_bounds; // Calculated bounds of the room.
};
