//
// Created by ericy on 15/11/2025.
//

#include "Lava.h"

#include <iostream>

#include "Constants.h"
#include "Portal.h"

Lava::Lava(Portal& portal): portal(portal) {
    loadSprite();
    setupSprites();
}

void Lava::loadSprite() {
    lavaSprite = za::Sprite{.textureRect = {{0.f, 0.f}, {32.f, 24.f}}};
}

void Lava::setupSprites() {
    lavaHitboxes.clear();
}


void Lava::tick(Player& player) {
    for (auto& hitbox : lavaHitboxes) {
        if (player.playerHitbox.intersects(hitbox)) {
            player.resetPosition();
        }
    }
}

void Lava::render(za::RenderWindow& window) {
    if (portal.currentLevel == 2) {
        lavaHitboxes.clear();

        for (int i = 0; i < 160; i += 32) {
            lavaSprite.position = {firstX + i, firstY};

            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);
            window.draw(lavaSprite, {.texture = &lavaTexture});
        }

        float secondX = 288 + 192; // 160 (first 5 sprites) + 32 (tile in between)

        for (int i = 0; i < 160; i += 32) {
            lavaSprite.position = {secondX + i, firstY};

            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);
            window.draw(lavaSprite, {.texture = &lavaTexture});
        }

    }

    else if (portal.currentLevel == 3) {
        lavaHitboxes.clear();

        for (int i = 0; i < 320; i += 32) {
            lavaSprite.position = {lvl3X + i, 712.f};
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            window.draw(lavaSprite, {.texture = &lavaTexture});
        }

    }

    else if (portal.currentLevel == 4) {
        lavaHitboxes.clear();

        for (int i = 0; i < 382; i += 32) {
            lavaSprite.position = {lvl4X + i, 552.f};
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            window.draw(lavaSprite, {.texture = &lavaTexture});
        }
    }

    else if (portal.currentLevel == 5) {
        lavaHitboxes.clear();

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.position = {firstLvl5X + i, 744.f};
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            window.draw(lavaSprite, {.texture = &lavaTexture});
        }

        float secondLvl5X = 576 + 160; // 128 * 4 + 32

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.position = {secondLvl5X + i, 744.f};
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            window.draw(lavaSprite, {.texture = &lavaTexture});
        }

        // top lava

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.position = {thirdLvl5x + i, 456.f};
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);


            window.draw(lavaSprite, {.texture = &lavaTexture});
        }

        float fourthLvl5X = 288 + 160; // 128 * 4 + 32

        for (int i = 0; i < 128; i += 32) {
            lavaSprite.position = {fourthLvl5X + i, 456.f};
            lavaHitbox = lavaSprite.getGlobalBounds();

            lavaHitboxes.push_back(lavaHitbox);

            window.draw(lavaSprite, {.texture = &lavaTexture});
        }
    }
}



