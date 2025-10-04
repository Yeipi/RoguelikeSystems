#include <imgui.h>
#include <imgui-SFML.h>
#include "App.h"
#include <iostream>

int main()
{
  App& app = App::GetInstance();

  APP_STATUS initResult = app.Init();

  if (initResult != SUCCESS)
  {
    std::cerr << "Application initialization failed with error code: "
              << initResult
              <<std::endl;
    return static_cast<int32>(initResult);
  }

  app.Run();

  return APP_STATUS::SUCCESS;
}

