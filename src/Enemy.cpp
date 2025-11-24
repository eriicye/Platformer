//
// Created by ericy on 8/11/2025.
//

#include "Enemy.h"

#include <iostream>

Enemy::Enemy() {
    loadSprites();
}

void Enemy::loadSprites() {
    if (!enemyTexture.loadFromFile("..//res//map//blob.png")) {
        std::cerr << "Failed to load blob image";
    }

    enemySprite.setTexture(enemyTexture);
    enemySprite.setPosition(xPos, yPos);
}

void Enemy::setHitbox() {
    enemyHitbox = enemySprite.getGlobalBounds();

    hitboxShape.setPosition(enemyHitbox.left, enemyHitbox.top);
    hitboxShape.setFillColor(sf::Color(255, 255, 255, 0));
    hitboxShape.setOutlineThickness(2.0f);
    hitboxShape.setOutlineColor(sf::Color::Red);
    hitboxShape.setSize(sf::Vector2f(enemyHitbox.width, enemyHitbox.height));
}


void Enemy::tick(Portal& portal) {

    if (portal.currentLevel == 1) {
        level2initialised = false;;

        if (level1initialised == false) {
            xPos = 408;
            yPos = 606;

            level1initialised = true;
        }

        if (xPos >= 408 && !(xPos >= 695)) {
            vel = vel;
        }

        else {
            vel = -vel;
        }
    }

    else if (portal.currentLevel == 2) {
        level1initialised = false;

        if (level2initialised == false) {
            xPos = 955;
            yPos = 670;

            level2initialised = true;
        }

        if (xPos >= 955 && xPos < 1140) {
            vel = vel;
        }

        else {
            vel = -vel;
        }
    }

    else if (portal.currentLevel == 3) {
        xPos = 1000;
        yPos = 1000;
    }

    else if (portal.currentLevel == 4) {
        xPos = 1000;
        yPos = 1000;
    }

    else if (portal.currentLevel == 5) {
        xPos = 1000;
        yPos = 1000;
    }

    xPos += vel;
    enemySprite.setPosition(xPos, yPos);

    setHitbox();
}

void Enemy::render(sf::RenderWindow& window) {
    window.draw(enemySprite);

    window.draw(hitboxShape);
}


