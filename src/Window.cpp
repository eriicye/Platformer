//
// Created by ericy on 7/10/2025.
//

#include "Window.h"
#include "Constants.h"
#include "Map.h"
#include "Player.h"

Player player;
Map map;

Window::Window()
    : window(sf::VideoMode(Constants::WIDTH, Constants::HEIGHT),
             Constants::TITLE,
             sf::Style::Close) {

    window.setFramerateLimit(Constants::FPS);
}

void Window::tick() {
    map.tick(player);
    player.tick(map);
}

void Window::render() {
    map.render(window);
    player.render(window);
}

void Window::run() {
    while (window.isOpen()) {
        float currentTime = clock.restart().asSeconds();
        float frames = 1.0f / currentTime;

        window.setTitle(std::string(Constants::TITLE) + " | " + std::to_string(frames));

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        window.clear();

        tick();
        render();

        window.display();
    }
}


