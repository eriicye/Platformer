//
// Created by ericy on 25/11/2025.
//

#include "MovingPlatforms.h"

#include <iostream>
#include "Constants.h"
#include "Portal.h"

MovingPlatforms::MovingPlatforms(Portal& portal) : portal(portal){
    setupSprite();
}

void MovingPlatforms::setupSprite() {
    if (!platformTexture.loadFromFile("..//res//map//tileset.png")) {
        std::cerr << "Failed to load in tileset" << "\n";
    }

    platformSprite.setTexture(platformTexture);
    platformSprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    platformSprite.setScale(Constants::SCALE, Constants::SCALE);

    platformSprite2.setTexture(platformTexture);
    platformSprite2.setTextureRect(sf::IntRect(0, 0, 32, 32));
    platformSprite2.setScale(Constants::SCALE, Constants::SCALE);

    platformSprite3.setTexture(platformTexture);
    platformSprite3.setTextureRect(sf::IntRect(0, 0, 32, 32));
    platformSprite3.setScale(Constants::SCALE, Constants::SCALE);

    // debug
    hitboxShape.setOutlineColor(sf::Color::Blue);
    hitboxShape.setOutlineThickness(-1.0);
    hitboxShape.setFillColor(sf::Color::Transparent);

    hitboxShape2.setOutlineColor(sf::Color::Blue);
    hitboxShape2.setOutlineThickness(-1.0);
    hitboxShape2.setFillColor(sf::Color::Transparent);

    hitboxShape3.setOutlineColor(sf::Color::Blue);
    hitboxShape3.setOutlineThickness(-1.0);
    hitboxShape3.setFillColor(sf::Color::Transparent);
}

void MovingPlatforms::tick() {
    if (portal.currentLevel == 3) {
        platformSprite.setPosition(sf::Vector2f(x, y));

        if (x <= 480) {
            vel = 1;
        }

        else if (x >= 770) {
            vel = -1;
        }

        platformSprite2.setPosition(sf::Vector2f(x2, y2));

        if (x2 <= 736) {
            vel2 = 1;
        }

        else if (x2 >= 1025) {
            vel2 = -1;
        }

        x += vel;
        x2 += vel2;
    }

    if (portal.currentLevel == 5) {
        platformSprite3.setPosition(x3, y3);

        if (y3 <= 150) {
            vel3 = 1;
        }

        else if (y3 >= 365) {
            vel3 = -1;
        }

        y3 += vel3;
    }

    setHitbox();
}

void MovingPlatforms::setHitbox() {
    movingHitbox = platformSprite.getGlobalBounds();

    movingHitbox.left += 32;
    movingHitbox.top += 32;
    movingHitbox.height /= 2;
    movingHitbox.width /= 2;

    hitboxShape.setPosition(movingHitbox.left, movingHitbox.top);
    hitboxShape.setFillColor(sf::Color(255, 255, 255, 0));
    hitboxShape.setOutlineThickness(-2.0f);
    hitboxShape.setOutlineColor(sf::Color::Blue);
    hitboxShape.setSize(sf::Vector2f(movingHitbox.width, movingHitbox.height));

    movingHitbox2 = platformSprite2.getGlobalBounds();

    movingHitbox2.left += 32;
    movingHitbox2.top += 32;
    movingHitbox2.height /= 2;
    movingHitbox2.width /= 2;

    hitboxShape2.setPosition(movingHitbox2.left, movingHitbox2.top);
    hitboxShape2.setFillColor(sf::Color(255, 255, 255, 0));
    hitboxShape2.setOutlineThickness(-2.0f);
    hitboxShape2.setOutlineColor(sf::Color::Blue);
    hitboxShape2.setSize(sf::Vector2f(movingHitbox2.width, movingHitbox2.height));

    movingHitbox3 = platformSprite3.getGlobalBounds();

    movingHitbox3.left += 32;
    movingHitbox3.top += 32;
    movingHitbox3.height /= 2;
    movingHitbox3.width /= 2;

    hitboxShape3.setPosition(movingHitbox3.left, movingHitbox3.top);
    hitboxShape3.setFillColor(sf::Color(255, 255, 255, 0));
    hitboxShape3.setOutlineThickness(-2.0f);
    hitboxShape3.setOutlineColor(sf::Color::Blue);
    hitboxShape3.setSize(sf::Vector2f(movingHitbox3.width, movingHitbox3.height));
}

void MovingPlatforms::render(sf::RenderWindow& window) {
    if (portal.currentLevel == 3) {
        window.draw(platformSprite);
        window.draw(platformSprite2);

        window.draw(hitboxShape);
        window.draw(hitboxShape2);
    }

    if (portal.currentLevel == 5) {
        window.draw(platformSprite3);

        window.draw(hitboxShape3);
    }
}