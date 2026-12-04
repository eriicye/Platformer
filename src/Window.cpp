//
// Created by ericy on 7/10/2025.
//

#include "Window.h"

#include "Zancle/Chrono/Time.hpp" // Clock.hpp only forward-declares za::Time
#include "Zancle/Window/Event.hpp"

#include "Constants.h"

Window::Window()
    : window(za::RenderWindow::create({.size = {Constants::WIDTH, Constants::HEIGHT},
                                       .title = Constants::TITLE,
                                       .resizable = false,
                                       .vsync = true}).value()),
      map(portal),
      lava(portal),
      movingPlatforms(portal) {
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
    // The game logic is written "per frame" (no delta time), so run it at a fixed rate regardless of how fast
    // the display refreshes (vsync can be 60, 120, 144 Hz...).
    constexpr float tickLength = 1.0f / static_cast<float>(Constants::FPS);
    constexpr float maxCatchUp = 0.25f; // avoids a burst of ticks after the tab was in the background

    float accumulator = 0.0f;
    clock.restart(); // discard the time spent loading assets

    while (true) {
        accumulator += clock.restart().asSeconds();

        if (accumulator > maxCatchUp) {
            accumulator = maxCatchUp;
        }

        while (const auto event = window.pollEvent()) {
            if (event->is<za::Event::Closed>()) {
                return;
            }
        }

        while (accumulator >= tickLength) {
            tick();
            accumulator -= tickLength;
        }

        window.clear();
        render();
        window.display();
    }
}
