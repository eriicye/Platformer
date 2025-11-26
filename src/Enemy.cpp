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
    hitboxShape.setOutlineThickness(-2.0f);
    hitboxShape.setOutlineColor(sf::Color::Red);
    hitboxShape.setSize(sf::Vector2f(enemyHitbox.width, enemyHitbox.height));
}


void Enemy::tick(Portal& portal) {

    if (portal.currentLevel == 1) {
        level2initialised = false;
        level3initialised = false;
        level4initialised = false;
        level5initialised = false;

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
        level3initialised = false;
        level4initialised = false;
        level5initialised = false;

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
        level1initialised = false;
        level2initialised = false;
        level4initialised = false;
        level5initialised = false;

        if (level3initialised == false) {
            xPos = 444;
            yPos = 188;

            level3initialised = true;
        }

        if (xPos >= 444 && xPos < 727) {
            vel = vel;
        }

        else {
            vel = -vel;
        }
    }

    else if (portal.currentLevel == 4) {
        level1initialised = false;
        level2initialised = false;
        level3initialised = false;
        level5initialised = false;

        if (level4initialised == false) {
            xPos = 444;
            yPos = 284;

            level4initialised = true;
        }

        if (xPos >= 444 && xPos < 665) {
            vel = vel;
        }

        else {
            vel = -vel;
        }
    }

    else if (portal.currentLevel == 5) {
        level1initialised = false;
        level2initialised = false;
        level3initialised = false;
        level4initialised = false;

        if (level5initialised == false) {
            xPos = 759;
            yPos = 350;

            level5initialised = true;
        }

        if (xPos >= 759 && xPos < 950) {
            vel = vel;
        }

        else {
            vel = -vel;
        }
    }

    xPos += vel;
    enemySprite.setPosition(xPos, yPos);

    setHitbox();
}

void Enemy::render(sf::RenderWindow& window) {
    window.draw(enemySprite);

    window.draw(hitboxShape);
}


