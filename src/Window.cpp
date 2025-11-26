//
// Created by ericy on 7/10/2025.
//

#include "Window.h"
#include "Constants.h"
#include "Enemy.h"
#include "Lava.h"
#include "Map.h"
#include "MovingPlatforms.h"
#include "Player.h"
#include "Portal.h"

Player player;
Portal portal;
Map map(portal);
Enemy enemy;
Lava lava(portal);
MovingPlatforms movingPlatforms(portal);

Window::Window()
    : window(sf::VideoMode(Constants::WIDTH, Constants::HEIGHT),
             Constants::TITLE,
             sf::Style::Close) {

    window.setFramerateLimit(Constants::FPS);
}

void Window::tick() {
    player.tick(enemy, portal);
    portal.tick(player, map);
    map.tick(player, movingPlatforms);
    enemy.tick(portal);
    lava.tick(player);
    movingPlatforms.tick();
}

void Window::render() {
    map.render(window);
    player.render(window);
    portal.render(window);
    enemy.render(window);
    lava.render(window);
    movingPlatforms.render(window);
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


