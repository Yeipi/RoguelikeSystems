#pragma once

#include "Room.h"

enum APP_STATUS
{
  SUCCESS,
  INIT_FAILED,
  WINDOW_CREATE_FAILED,
  IMGUI_INIT_FAILED,
  EXIT_REQUESTED
};

class App
{
public:
  virtual ~App() = default;

  /*!
   * @brief Initialize the application.
   *
   * @return APP_STATUS Status code indicating success or type of failure.
   */
  virtual APP_STATUS Init();

  /*!
   * @brief Main application loop.
   */
  virtual void Run();

  APP_STATUS ProcessEvents();


  /*!
   * @brief Shutdown the application and release resources.
   */
  virtual void Shutdown();

  /*!
   * @brief Get the singleton instance of the application.
   *
   * @return App& Reference to the singleton instance.
   */
  static App& GetInstance()
  {
    static App instance;
    return instance;
  }

private:

  App() = default;

  /*!
   * @brief Update the application logic.
   *
   * @param _deltaTime Time elapsed since last frame in seconds.
   */
  void Update(float _deltaTime);
  
  /*!
   * @brief Update ImGui elements.
   *
   * @param _deltaTime Time elapsed since last frame.
   */
  void UpdateImGui(sf::Time _deltaTime);

  /*!
   * @brief Render the application.
   */
  void Render();

  /*!
   * @brief Generate random rooms within a circle.
   */
  void GenerateRooms();

  void SetUI();

  ShrdPtr<sf::RenderWindow> m_window = nullptr; // Main application window
  std::vector<ShrdPtr<Room>> m_rooms;            // Collection of rooms

  static const sf::Vector2u ScreenSize;   // Screen dimensions
  static const sf::Vector2u ScreenCenter; // Screen center point

  //Vector2u m_tilesPerRoom = { 3, 3 }; // Size of each room
  uint32 m_roomCount = 100;           // Number of rooms to generate
  uint32 m_circleRadius = 150;         // Radius of the circle within which rooms are placed
  sf::Vector2i m_minMaxCollumns = { 3, 7 }; // Min and max number of columns per room.
  sf::Vector2i m_minMaxRows = { 3, 7 }; // Min and max number of rows per room.
  uint32 m_seed = 2462195450; // Seed for random number generation.
  bool m_useRandomSeed = false;
};

