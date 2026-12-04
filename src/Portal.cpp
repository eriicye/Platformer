//
// Created by ericy on 2/11/2025.
//

#include "Portal.h"
#include "Constants.h"

#include <iostream>

#include "Map.h"
#include "Player.h"

namespace {
    void loadAllLevels(Map& map) {
        map.loadMap(assetPath("levels/level01.txt"), assetPath("levels/level02.txt"), assetPath("levels/level03.txt"),
            assetPath("levels/level04.txt"), assetPath("levels/level05.txt"));
    }
}

Portal::Portal() {
    initialiseSprite();
}

void Portal::initialiseSprite() {
    portalSprite = za::Sprite{.position = {static_cast<float>(x), static_cast<float>(y)},
                              .scale = {Constants::SCALE_F, Constants::SCALE_F},
                              .textureRect = portalTexture.getRect()};

    setHitbox();
}

void Portal::setHitbox() {
    portalHitbox = portalSprite.getGlobalBounds();
}

void Portal::resetPos(int x, int y) {
    portalSprite.position = {static_cast<float>(x), static_cast<float>(y)};
}

void Portal::tick(Player& player, Map& map) {
    if (nextLevel) {
        currentLevel++;
        nextLevel = false;

        loadAllLevels(map);

        if (currentLevel == 1) {
            currentLevel = 1;
            loadAllLevels(map);
            resetPos(32, 36);
            setHitbox();
        }

        else if (currentLevel == 2) {
            currentLevel = 2;
            loadAllLevels(map);
            resetPos(98, 292);
            setHitbox();
        }

        else if (currentLevel == 3) {
            currentLevel = 3;
            loadAllLevels(map);
            resetPos(1140, 100);
            setHitbox();
        }

        else if (currentLevel == 4) {
            currentLevel = 4;
            loadAllLevels(map);
            resetPos(1140, 324);
            setHitbox();
        }

        else if (currentLevel == 5) {
            currentLevel = 5;
            loadAllLevels(map);
            resetPos(340, 100);
            setHitbox();
        }

        else if (currentLevel == 6) {
            // The original called exit(0) here. In a browser that would leave a dead, frozen page,
            // so the game restarts from level 1 instead.
            currentLevel = 1;
            loadAllLevels(map);
            resetPos(32, 36);
            setHitbox();
        }

        setHitbox();
    }
}

void Portal::render(za::RenderWindow& window) {
    window.draw(portalSprite, {.texture = &portalTexture});
}
