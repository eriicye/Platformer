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

    movingHitbox2 = platformSprite2.getGlobalBounds();

    movingHitbox2.left += 32;
    movingHitbox2.top += 32;
    movingHitbox2.height /= 2;
    movingHitbox2.width /= 2;

    movingHitbox3 = platformSprite3.getGlobalBounds();

    movingHitbox3.left += 32;
    movingHitbox3.top += 32;
    movingHitbox3.height /= 2;
    movingHitbox3.width /= 2;
}

void MovingPlatforms::render(sf::RenderWindow& window) {
    if (portal.currentLevel == 3) {
        window.draw(platformSprite);
        window.draw(platformSprite2);

    }

    if (portal.currentLevel == 5) {
        window.draw(platformSprite3);
    }
}