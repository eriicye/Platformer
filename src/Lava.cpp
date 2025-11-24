//
// Created by ericy on 15/11/2025.
//

#include "Lava.h"

#include <iostream>
#include <thread>

#include "Constants.h"
#include "Portal.h"

Lava::Lava(Portal& portal): portal(portal) {
    loadSprite();
    setupSprites();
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

void Lava::setupSprites() {

    lavaHitboxes.clear();
    hitboxShapes.clear();
}


void Lava::tick(Player& player) {
    for (auto& hitbox : lavaHitboxes) {
        if (player.playerHitbox.intersects(hitbox)) {
            player.resetPosition();
        }
    }
}

void Lava::render(sf::RenderWindow& window) {
    if (portal.currentLevel == 2) {
        hitboxShapes.clear();
        lavaHitboxes.clear();

        for (int i = 0; i < 160; i += 32) {
            lavaSprite.setPosition(firstX + i, firstY);

            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        float secondX = 288 + 192; // 160 (first 5 sprites) + 32 (tile in between)

        for (int i = 0; i < 160; i += 32) {
            lavaSprite.setPosition(secondX + i, firstY);

            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        // debugging
        for (auto& hitbox : hitboxShapes) {
            window.draw(hitbox);
        }
    }

    else if (portal.currentLevel == 3) {
        hitboxShapes.clear();
        lavaHitboxes.clear();

        for (int i = 0; i < 320; i += 32) {
            lavaSprite.setPosition(lvl3X + i, 712);
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        // debugging
        for (auto& hitbox : hitboxShapes) {
            window.draw(hitbox);
        }
    }

    else if (portal.currentLevel == 4) {
        hitboxShapes.clear();
        lavaHitboxes.clear();

        for (int i = 0; i < 382; i += 32) {
            lavaSprite.setPosition(lvl4X + i, 552);
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        // debugging
        for (auto& hitbox : hitboxShapes) {
            window.draw(hitbox);
        }
    }

    else if (portal.currentLevel == 5) {
        hitboxShapes.clear();
        lavaHitboxes.clear();

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.setPosition(firstLvl5X + i, 744);
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        float secondLvl5X = 576 + 160; // 128 * 4 + 32

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.setPosition(secondLvl5X + i, 744);
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        // top lava

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.setPosition(thirdLvl5x + i, 456);
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        float fourthLvl5X = 288 + 160; // 128 * 4 + 32

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.setPosition(fourthLvl5X + i, 456);
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            hitboxShape.setSize(sf::Vector2f(lavaHitbox.width, lavaHitbox.height));
            hitboxShape.setPosition(lavaHitbox.left, lavaHitbox.top);
            hitboxShapes.push_back(hitboxShape);

            window.draw(lavaSprite);
        }

        // debugging
        for (auto& hitbox : hitboxShapes) {
            window.draw(hitbox);
        }
    }
}



