#include "Map.h"

#include <iostream>
#include <fstream>

#include "Constants.h"
#include "Player.h"
#include "Portal.h"

Map::Map(Portal& portal) : portal(portal) {
    loadSprites();
    loadMap(assetPath("levels/level01.txt"), assetPath("levels/level02.txt"), assetPath("levels/level03.txt"),
        assetPath("levels/level04.txt"), assetPath("levels/level05.txt"));
}

void Map::loadMap(const std::string& one, const std::string& two,
    const std::string& three, const std::string& four, const std::string& five) {

    std::ifstream file;

    if (portal.currentLevel == 1) {
        file.open(one);
    }

    else if (portal.currentLevel == 2) {
        file.open(two);
    }

    else if (portal.currentLevel == 3) {
        file.open(three);
    }

    else if (portal.currentLevel == 4) {
        file.open(four);
    }

    else if (portal.currentLevel == 5) {
        file.open(five);
    }

    if (!file.is_open()) {
        std::cerr << "Failed to open level file for level " << portal.currentLevel << "\n";
    }

    float x = 0;
    float y = 0;

    std::string line;
    tilesOnScreen.clear();
    tileHitboxes.clear();

    while (std::getline(file, line)) {
        x = 0;
        for (char i : line) {
            if (i < '0' || i > '9') continue;
            int tileIndex = i - '0';

            if (tileIndex == 0 || tileIndex == 1 || tileIndex == 3) {
                tiles[tileIndex].position = {x - 32, y - 32};
                tilesOnScreen.push_back(tiles[tileIndex]);
                tileHitbox = tiles[tileIndex].getGlobalBounds();

                tileHitbox.size.x = 32;
                tileHitbox.size.y = 32;

                tileHitbox.position.x += 32;
                tileHitbox.position.y += 32;

                tileHitboxes.push_back(tileHitbox);
            }

            x += 32;
        }
        y += 32;
    }
}

void Map::checkCollision(Player& player, MovingPlatforms& movingPlatforms) {
    for (auto& tile : tileHitboxes) {
        if (tile.intersects(player.playerHitbox)) {

            // ground collision detection - y-axis
            if (player.playerHitbox.position.y + player.playerHitbox.size.y >= tile.position.y) {
                player.velocity = 0;
                player.yPos -= Constants::velocity - 4;
            }

            // head collision detection - y-axis
            if (player.playerHitbox.position.y <= tile.position.y + tile.size.y
                && player.playerHitbox.position.y + player.playerHitbox.size.y > tile.position.y + tile.size.y) {

                    player.yPos += Constants::velocity + 8;
                }

                // TODO X-AXIS COLLISION
            }
    }

    if (portal.currentLevel == 3) {
        if (movingPlatforms.movingHitbox.intersects(player.playerHitbox) ||
        movingPlatforms.movingHitbox2.intersects(player.playerHitbox)) {
            if (player.playerHitbox.position.y + player.playerHitbox.size.y >= movingPlatforms.movingHitbox.position.y ||
                player.playerHitbox.position.y + player.playerHitbox.size.y >= movingPlatforms.movingHitbox2.position.y) {
                player.velocity = 0;
                player.yPos -= Constants::velocity - 4;
                }
        }
    }

    if (portal.currentLevel == 5) {
        if (movingPlatforms.movingHitbox3.intersects(player.playerHitbox)) {
            if (player.playerHitbox.position.y + player.playerHitbox.size.y >= movingPlatforms.movingHitbox3.position.y) {
                player.velocity = 0;
                player.yPos -= Constants::velocity - 2.5f;
            }
        }
    }
}

void Map::loadSprites() {
    constexpr float scale = Constants::SCALE_F;

    backgroundSprite = za::Sprite{.scale = {4.f, 4.f}, .textureRect = backgroundTexture.getRect()};

    tiles.resize(10);

    // grass
    tiles[0] = za::Sprite{.scale = {scale, scale}, .textureRect = {{0.f, 0.f}, {32.f, 32.f}}};

    // dirt
    tiles[1] = za::Sprite{.scale = {scale, scale}, .textureRect = {{0.f, 32.f}, {32.f, 32.f}}};

    // transparent
    tiles[2] = za::Sprite{};
}

void Map::tick(Player& player, MovingPlatforms& movingPlatforms) {
    checkCollision(player, movingPlatforms);
}

void Map::render(za::RenderWindow& window) {
    window.draw(backgroundSprite, {.texture = &backgroundTexture});

    for (auto& tile : tilesOnScreen) {
        window.draw(tile, {.texture = &tilesetTexture});
    }
}
