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


void Enemy::tick() {
    if (xPos >= 408 && !(xPos >= 695)) {
        vel = vel;
    }

    else {
        vel = -vel;
    }

    xPos += vel;
    enemySprite.setPosition(xPos, yPos);

    setHitbox();
}

void Enemy::render(sf::RenderWindow& window) {
    window.draw(enemySprite);

    window.draw(hitboxShape);
}


