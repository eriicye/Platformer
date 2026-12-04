//
// Created by ericy on 7/10/2025.
//

#include "Player.h"

#include <cmath>
#include <iostream>
#include <string>

#include "Zancle/Window/Keyboard.hpp"

#include "Assets.h"
#include "Constants.h"
#include "Map.h"
#include "Portal.h"
#include "Lava.h"
#include "MovingPlatforms.h"

Player::Player() {
    loadSprites();
}

void Player::loadSprites() {
    constexpr float scale = Constants::SCALE_F;

    // run sprites
    runTextures.reserve(6);

    for (int i = 0; i < 6; i++) {
        runTextures.push_back(loadTexture("player/player-run-" + std::to_string(i) + Constants::fileTypePNG));

        runSprites[i] = za::Sprite{.position = {xPos, yPos},
                                   .scale = {scale, scale},
                                   .textureRect = runTextures[i].getRect()};
    }

    // idle sprites
    idleTextures.reserve(4);

    for (int i = 0; i < 4; i++) {
        idleTextures.push_back(loadTexture("player/player-idle-" + std::to_string(i) + Constants::fileTypePNG));

        idleSprites[i] = za::Sprite{.position = {xPos, yPos},
                                    .scale = {scale, scale},
                                    .textureRect = idleTextures[i].getRect()};
    }

    currentSprite = idleSprites[0];
    currentTexture = &idleTextures[0];
}

void Player::updateIdleAnimation() {
    if (lastPressed == "right") {
        for (int i = 0; i < 4; i++) {
            idleSprites[i].origin = {0.0f, 0.0f};
            idleSprites[i].scale = {Constants::SCALE_F, Constants::SCALE_F};
        }
    }

    if (lastPressed == "left") {
        for (int i = 0; i < 4; i++) {
            idleSprites[i].origin = {49.5f, 0.0f};
            idleSprites[i].scale = {-Constants::SCALE_F, Constants::SCALE_F};
        }
    }

    if (!za::Keyboard::isKeyPressed(za::Keyboard::Key::Right) &&
        !za::Keyboard::isKeyPressed(za::Keyboard::Key::Left) &&
        !za::Keyboard::isKeyPressed(za::Keyboard::Key::Up) &&
        !za::Keyboard::isKeyPressed(za::Keyboard::Key::Down)) {

        aniCounter += 0.15;

        if (aniCounter >= 4.0f) {
            aniCounter = 0.0f;
        }

        int frame = static_cast<int>(std::floor(aniCounter));
        currentSprite = idleSprites[frame];
        currentTexture = &idleTextures[frame];
    }
}

void Player::updateRunAnimation() {
    aniCounter += 0.15;

    if (aniCounter >= 6.0f) {
        aniCounter = 0.0f;
    }

    int frame = static_cast<int>(std::floor(aniCounter));
    currentSprite = runSprites[frame];
    currentTexture = &runTextures[frame];
}

void Player::updateHitbox() {
    playerHitbox = currentSprite.getGlobalBounds();

    playerHitbox.size.x -= 37;
    playerHitbox.size.y -= 28;
    playerHitbox.position.y += 25;
    playerHitbox.position.x += 19;

}


void Player::detectCollision(Enemy& enemy, Portal& portal) {
    playerHitbox = currentSprite.getGlobalBounds();

    playerHitbox.size.x -= 37;
    playerHitbox.size.y -= 28;
    playerHitbox.position.y += 25;
    playerHitbox.position.x += 19;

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
    if (za::Keyboard::isKeyPressed(za::Keyboard::Key::Up)) {
        yPos -= Constants::velocity + 5;
        updateHitbox();
    }

    if (za::Keyboard::isKeyPressed(za::Keyboard::Key::Left)) {
        xPos -= Constants::velocity;

        for (int i = 0; i < 6; i++) {
            runSprites[i].origin = {49.5f, 0.0f};
            runSprites[i].scale = {-Constants::SCALE_F, Constants::SCALE_F};
        }

        updateHitbox();

        updateRunAnimation();
        lastPressed = "left";
    }

    if (za::Keyboard::isKeyPressed(za::Keyboard::Key::Right)) {
        xPos += Constants::velocity;

        for (int i = 0; i < 6; i++) {
            runSprites[i].origin = {0.0f, 0.0f};
            runSprites[i].scale = {Constants::SCALE_F, Constants::SCALE_F};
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

    currentSprite.position = {xPos, yPos};

    detectCollision(enemy, portal);
}

void Player::render(za::RenderWindow& window) {
    window.draw(currentSprite, {.texture = currentTexture});
}
