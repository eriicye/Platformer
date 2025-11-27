//
// Created by ericy on 7/10/2025.
//

#include "Player.h"

#include <cmath>
#include <thread>
#include <iostream>

#include "Constants.h"
#include "Map.h"
#include "Portal.h"
#include "Lava.h"
#include "MovingPlatforms.h"

Player::Player() {
    loadSprites();
}

void Player::loadSprites() {

    // run sprites
    for (int i = 0; i < 6; i++) {
        if (!runTextures[i].loadFromFile("..//res//player//player-run-" + std::to_string(i) + Constants::fileTypePNG)) {
            std::cerr << "Failed to load images" << "\n";
        }

        runSprites[i].setTexture(runTextures[i]);
        runSprites[i].setPosition(sf::Vector2f(xPos, yPos));
        runSprites[i].setScale(sf::Vector2f(Constants::SCALE, Constants::SCALE));
    }

    // idle sprites
    for (int i = 0; i < 4; i++) {
        if (!idleTextures[i].loadFromFile("..//res//player//player-idle-" + std::to_string(i) + Constants::fileTypePNG)) {
            std::cerr << "Failed to load images" << "\n";
        }

        idleSprites[i].setTexture(idleTextures[i]);
        idleSprites[i].setPosition(sf::Vector2f(xPos, yPos));
        idleSprites[i].setScale(sf::Vector2f(Constants::SCALE, Constants::SCALE));
    }
}

void Player::updateIdleAnimation() {
    if (lastPressed == "right") {
        for (int i = 0; i < 4; i++) {
            idleSprites[i].setOrigin(sf::Vector2f(0.0f, 0.0f));
            idleSprites[i].setScale(Constants::SCALE, Constants::SCALE);
        }
    }

    if (lastPressed == "left") {
        for (int i = 0; i < 4; i++) {
            idleSprites[i].setOrigin(sf::Vector2f(49.5f, 0.0f));
            idleSprites[i].setScale(-Constants::SCALE, Constants::SCALE);
        }
    }

    if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Right) &&
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Left) &&
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Up) &&
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {

        aniCounter += 0.15;

        if (aniCounter >= 4.0f) {
            aniCounter = 0.0f;
        }

        int frame = static_cast<int>(std::floor(aniCounter));
        currentSprite = idleSprites[frame];
    }
}

void Player::updateRunAnimation() {
    aniCounter += 0.15;

    if (aniCounter >= 6.0f) {
        aniCounter = 0.0f;
    }

    int frame = static_cast<int>(std::floor(aniCounter));
    currentSprite = runSprites[frame];
}

void Player::updateHitbox() {
    playerHitbox = currentSprite.getGlobalBounds();

    playerHitbox.width -= 37;
    playerHitbox.height -= 28;
    playerHitbox.top += 25;
    playerHitbox.left += 19;

    hitboxShape.setPosition(playerHitbox.left, playerHitbox.top);
    hitboxShape.setSize(sf::Vector2f(playerHitbox.width, playerHitbox.height));
}


void Player::detectCollision(Enemy& enemy, Portal& portal) {
    playerHitbox = currentSprite.getGlobalBounds();

    playerHitbox.width -= 37;
    playerHitbox.height -= 28;
    playerHitbox.top += 25;
    playerHitbox.left += 19;

    hitboxShape.setPosition(playerHitbox.left, playerHitbox.top);
    hitboxShape.setFillColor(sf::Color(255, 255, 255, 0));
    hitboxShape.setOutlineThickness(2.0f);
    hitboxShape.setOutlineColor(sf::Color::Red);
    hitboxShape.setSize(sf::Vector2f(playerHitbox.width, playerHitbox.height));

    // collision between enemy

    if (playerHitbox.intersects(enemy.enemyHitbox)) {
        resetPosition();
    }

    // collision between portal

    if (playerHitbox.intersects(portal.portalHitbox)) {
        portal.nextLevel = true;
        resetPosition();
    }

}

void Player::resetPosition() {
    yPos = 865.0f;
    xPos = 60.0f;
}


void Player::tick(Enemy& enemy, Portal& portal) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
        xPos = 60.0f;
        yPos = 400.0f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        yPos -= Constants::velocity + 5;
        updateHitbox();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        xPos -= Constants::velocity;

        for (int i = 0; i < 6; i++) {
            runSprites[i].setOrigin(sf::Vector2f(49.5, 0.0f));
            runSprites[i].setScale(-Constants::SCALE, Constants::SCALE);
        }

        updateHitbox();

        updateRunAnimation();
        lastPressed = "left";
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        xPos += Constants::velocity;

        for (int i = 0; i < 6; i++) {
            runSprites[i].setOrigin(sf::Vector2f(0.0f, 0.0f));
            runSprites[i].setScale(Constants::SCALE, Constants::SCALE);
        }

        updateHitbox();

        updateRunAnimation();
        lastPressed = "right";
    }

    if (yPos >= 1100) {
        resetPosition();
    }

    if (yPos <= 9) {
        yPos = 9;
    }

    if (xPos <= -20) {
        xPos = -20;
    }

    if (xPos >= 1135) {
        xPos = 1135;
    }

    velocity += gravity;
    yPos += velocity;

    updateIdleAnimation();

    currentSprite.setPosition(sf::Vector2f(xPos, yPos));

    detectCollision(enemy, portal);
}

void Player::render(sf::RenderWindow& window) {
    window.draw(currentSprite);

    window.draw(hitboxShape);
}
