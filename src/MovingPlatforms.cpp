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
    // all three platforms use the grass tile of the tileset
    const za::Sprite platform{.scale = {Constants::SCALE_F, Constants::SCALE_F},
                              .textureRect = {{0.f, 0.f}, {32.f, 32.f}}};

    platformSprite = platform;
    platformSprite2 = platform;
    platformSprite3 = platform;
}

void MovingPlatforms::tick() {
    if (portal.currentLevel == 3) {
        platformSprite.position = {x, y};

        if (x <= 480) {
            vel = 1;
        }

        else if (x >= 770) {
            vel = -1;
        }

        platformSprite2.position = {x2, y2};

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
        platformSprite3.position = {x3, y3};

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

    movingHitbox.position.x += 32;
    movingHitbox.position.y += 32;
    movingHitbox.size.y /= 2;
    movingHitbox.size.x /= 2;

    movingHitbox2 = platformSprite2.getGlobalBounds();

    movingHitbox2.position.x += 32;
    movingHitbox2.position.y += 32;
    movingHitbox2.size.y /= 2;
    movingHitbox2.size.x /= 2;

    movingHitbox3 = platformSprite3.getGlobalBounds();

    movingHitbox3.position.x += 32;
    movingHitbox3.position.y += 32;
    movingHitbox3.size.y /= 2;
    movingHitbox3.size.x /= 2;
}

void MovingPlatforms::render(za::RenderWindow& window) {
    if (portal.currentLevel == 3) {
        window.draw(platformSprite, {.texture = &platformTexture});
        window.draw(platformSprite2, {.texture = &platformTexture});

    }

    if (portal.currentLevel == 5) {
        window.draw(platformSprite3, {.texture = &platformTexture});
    }
}
