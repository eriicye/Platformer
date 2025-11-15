//
// Created by ericy on 15/11/2025.
//

#include "Lava.h"

#include <iostream>
#include <thread>

#include "Constants.h"
#include "Portal.h"

Lava::Lava(Portal& portal) {
    this->portal = portal;

    loadSprite();
}

void Lava::loadSprite() {
    if (!lavaTexture.loadFromFile("..//res//map//lava.png")) {
        std::cerr << "Failed to load lava file" << "\n";
    }

    lavaSprite.setTexture(lavaTexture);
    lavaSprite.setTextureRect(sf::IntRect(0, 0, 32, 24));
    lavaSprite.setOrigin(0, 0);

    // debugging
    hitboxShape.setOutlineColor(sf::Color::Yellow);
    hitboxShape.setOutlineThickness(-1.0);
    hitboxShape.setFillColor(sf::Color::Transparent);

}

void Lava::tick() {

}

void Lava::render(sf::RenderWindow& window) {
    if (portal.currentLevel == 2) {
        float firstX = 288;
        float firstY = 488;

        for (int i = 0; i < 160; i += 32) {
            window.draw(lavaSprite);

            lavaHitbox = lavaSprite.getGlobalBounds();
            lavaSprite.setPosition(firstX + i, firstY);


            // debugging
            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);

            window.draw(hitboxShape);
        }

        float secondX = 288 + 192; // 160 (first 5 sprites) + 32 (tile in between)

        for (int i = 0; i < 160; i += 32) {
            window.draw(lavaSprite);

            lavaHitbox = lavaSprite.getGlobalBounds();
            lavaSprite.setPosition(secondX + i, firstY);

            // debugging
            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);

            window.draw(hitboxShape);
        }

    }
}



