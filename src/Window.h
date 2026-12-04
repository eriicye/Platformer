//
// Created by ericy on 7/10/2025.
//

#ifndef WINDOW_H
#define WINDOW_H

#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Graphics/RenderWindow.hpp"

#include "Enemy.h"
#include "Lava.h"
#include "Map.h"
#include "MovingPlatforms.h"
#include "Player.h"
#include "Portal.h"

class Window {
public:
    Window();

    void run();

private:
    void tick();
    void render();

private:
    // Declaration order matters: the window (and its GL context) must exist before any texture is loaded,
    // and the portal must exist before the objects that hold a reference to it.
    za::RenderWindow window;
    za::Clock clock;

    Portal portal;
    Player player;
    Map map;
    Enemy enemy;
    Lava lava;
    MovingPlatforms movingPlatforms;
};



#endif //WINDOW_H
