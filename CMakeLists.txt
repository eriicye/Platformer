cmake_minimum_required(VERSION 3.10)
project(Platformer)

# Set SFML root path (if necessary)
set(SFML_DIR "C:/SFML/SFML-2.6.2/lib/cmake/SFML")

# Find the SFML package
find_package(SFML 2.6 REQUIRED system window graphics)

# Add your executable and link SFML libraries
add_executable(Platformer src/main.cpp src/Constants.h src/Window.h src/Window.cpp src/Player.h src/Player.cpp
                src/Map.h src/Map.cpp src/Portal.h src/Portal.cpp src/Enemy.h src/Enemy.cpp src/Lava.h src/Lava.cpp
                src/MovingPlatforms.h src/MovingPlatforms.cpp)

target_link_libraries(Platformer sfml-system sfml-window sfml-graphics)