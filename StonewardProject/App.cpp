#include "App.h"
#include <imgui.h>
#include <imgui-SFML.h>
#include <iostream>

APP_STATUS App::Init()
{
  m_window = std::make_shared<sf::RenderWindow>(sf::VideoMode(ScreenSize),
                                                "Stoneward Project");

  if (m_window == nullptr)
  {
    std::cerr << "Failed to create SFML window." << std::endl;
    return WINDOW_CREATE_FAILED;
  }

  // Initialize ImGui-SFML.
  if (!ImGui::SFML::Init(*m_window, true))
  {
    ImGui::SFML::Shutdown();
    std::cerr << "Failed to initialize ImGui-SFML." << std::endl;
    return IMGUI_INIT_FAILED;
  }

  return SUCCESS;
}

void App::Run()
{
  GenerateRooms();

  sf::Clock deltaClock;

  while (m_window->isOpen())
  {
    if (ProcessEvents() == EXIT_REQUESTED)
    {
      Shutdown();
      break;
    }

    //Calculate delta time.
    sf::Time deltaTime = deltaClock.restart();

    UpdateImGui(deltaTime);
    Update(deltaTime.asSeconds());

    Render();
  }
}

APP_STATUS App::ProcessEvents()
{
  while (const std::optional event = m_window->pollEvent())
  {
    ImGui::SFML::ProcessEvent(*m_window, *event);

    if (event->is<sf::Event::Closed>())
    {
      return EXIT_REQUESTED;
    }

    if (auto releasedKey = event->getIf<sf::Event::KeyReleased>())
    {
      //Regenerate rooms.
      if (releasedKey->code == sf::Keyboard::Key::R)
      {
        GenerateRooms();
      }

      //Clear rooms.
      if (releasedKey->code == sf::Keyboard::Key::C)
      {
        m_rooms.clear();
      }
    }
  }

  return SUCCESS;
}

void App::Update(float _deltaTime)
{
  
}

void App::UpdateImGui(sf::Time _deltaTime)
{
  ImGui::SFML::Update(*m_window, _deltaTime);

  SetUI();
}

void App::Render()
{
  m_window->clear(sf::Color(50, 50, 50));
  for (const auto& room : m_rooms)
  {
    room->Draw(m_window);
  }
  ImGui::SFML::Render(*m_window);
  m_window->display();
}

void App::GenerateRooms()
{
  m_rooms.clear();
  Vector2u roomSize;
  for (uint32 i = 0; i < m_roomCount; ++i)
  {
    //Generate random room size within min/max range.
    roomSize.x = static_cast<uint32>(Random(static_cast<float>(m_minMaxCollumns.x),
                                            static_cast<float>(m_minMaxCollumns.y)));
    roomSize.y = static_cast<uint32>(Random(static_cast<float>(m_minMaxRows.x), 
                                            static_cast<float>(m_minMaxRows.y)));

    auto room = m_rooms.emplace_back(std::make_shared<Room>(Vector2{ 0.0f, 0.0f },
                                                            roomSize,
                                                            sf::Color::Red));

    Vector2 pos = GetRandomPointInCircle(m_circleRadius);
    pos += Vector2(ScreenCenter);
    room->SetPosition(pos);
  }
}

void App::SetUI()
{
  ImGui::Begin("Stoneward Controls");
  
  if (ImGui::TreeNode("Room Generation"))
  {
    ImGui::InputInt2("Min/Max Collumns", &m_minMaxCollumns.x);
    ImGui::InputInt2("Min/Max Rows", &m_minMaxRows.x);
    ImGui::InputScalar("Room Count", ImGuiDataType_U32, &m_roomCount);
    ImGui::InputScalar("Circle Radius", ImGuiDataType_U32, &m_circleRadius);
    if (ImGui::Button("Generate Rooms (R)"))
    {
      GenerateRooms();
    }
    if (ImGui::Button("Clear Rooms (C)"))
    {
      m_rooms.clear();
    }
    ImGui::TreePop();

    if (ImGui::TreeNode("Room List"))
    {
      for (size_t i = 0; i < m_rooms.size(); ++i)
      {
        const auto& room = m_rooms[i];
        if (ImGui::TreeNode((void*)(intptr_t)i, "Room %zu", i))
        {
          Vector2 pos = room->GetPosition();
          float x = pos.x;
          float y = pos.y;
          if (ImGui::InputFloat2("Position", &x))
          {
            room->SetPosition({ x, y });
          }
          sf::Color color = room->GetColor();
          float colorVec[4] = { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, color.a / 255.0f };
          if (ImGui::ColorEdit4("Color", colorVec))
          {
            room->SetColor(sf::Color(static_cast<uint8>(colorVec[0] * 255),
                                     static_cast<uint8>(colorVec[1] * 255),
                                     static_cast<uint8>(colorVec[2] * 255),
                                     static_cast<uint8>(colorVec[3] * 255)));
          }
          ImGui::TreePop();
        }
      }
      ImGui::TreePop();

    }
  }

  ImGui::End();
}

const sf::Vector2u App::ScreenSize = { 1920, 1080 };
const sf::Vector2u App::ScreenCenter = ScreenSize / 2u;

void App::Shutdown()
{
  m_window->close();
  ImGui::SFML::Shutdown();
}