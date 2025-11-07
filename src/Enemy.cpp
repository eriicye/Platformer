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


void Enemy::tick() {
    if (xPos >= 408 && !(xPos >= 695)) {
        vel = vel;
    }

    else {
        vel = -vel;
    }

    xPos += vel;
    enemySprite.setPosition(xPos, yPos);
}

void Enemy::render(sf::RenderWindow& window) {
    window.draw(enemySprite);
}


