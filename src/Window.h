//
// Created by ericy on 7/10/2025.
//

#ifndef WINDOW_H
#define WINDOW_H

#include <SFML/Graphics.hpp>

class Window {
public:
    Window();

    void run();

private:
    void tick();
    void render();

private:
    sf::RenderWindow window;

    sf::Event event;
    sf::Clock clock;
};



#endif //WINDOW_H
