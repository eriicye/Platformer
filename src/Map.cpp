#include "Map.h"

#include <float.h>
#include <iostream>
#include <fstream>
#include <future>

#include "Constants.h"
#include "Player.h"
#include "Portal.h"

Map::Map(Portal& portal) : portal(portal) {

    // debugging - delete later
    tileCollisionBox.setOutlineColor(sf::Color::Blue);
    tileCollisionBox.setOutlineThickness(-1.0);
    tileCollisionBox.setFillColor(sf::Color::Transparent);

    loadSprites();
    loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
        "..//res//levels//level04.txt", "..//res//levels//level05.txt");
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

    float x = 0;
    float y = 0;

    std::string line;
    tilesOnScreen.clear();
    tileHitboxes.clear();
    hitboxDisplayed.clear();

    while (std::getline(file, line)) {
        x = 0;
        for (char i : line) {
            if (i < '0' || i > '9') continue;
            int tileIndex = i - '0';

            if (tileIndex == 0 || tileIndex == 1 || tileIndex == 3) {
                tiles[tileIndex].setPosition(x - 32, y - 32);
                tilesOnScreen.push_back(tiles[tileIndex]);
                tileHitbox = tiles[tileIndex].getGlobalBounds();

                tileHitbox.width = 32;
                tileHitbox.height = 32;

                tileHitbox.left += 32;
                tileHitbox.top += 32;

                tileHitboxes.push_back(tileHitbox);

                // debugging
                tileCollisionBox.setSize(sf::Vector2f(tileHitbox.width, tileHitbox.height));
                tileCollisionBox.setPosition(tileHitbox.left, tileHitbox.top);
                hitboxDisplayed.push_back(tileCollisionBox);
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
            if (player.playerHitbox.top + player.playerHitbox.height >= tile.top) {
                player.velocity = 0;
                player.yPos -= Constants::velocity - 4;
            }

                // head collision detection - y-axis
            if (player.playerHitbox.top <= tile.top + tile.height
                && player.playerHitbox.top + player.playerHitbox.height > tile.top + tile.height) {

                    player.yPos += Constants::velocity + 8;
                }

                // TODO X-AXIS COLLISION
            }
    }

    if (movingPlatforms.movingHitbox.intersects(player.playerHitbox) ||
        movingPlatforms.movingHitbox2.intersects(player.playerHitbox)) {
        if (player.playerHitbox.top + player.playerHitbox.height >= movingPlatforms.movingHitbox.top ||
            player.playerHitbox.top + player.playerHitbox.height >= movingPlatforms.movingHitbox2.top) {
            player.velocity = 0;
            player.yPos -= Constants::velocity - 4;
        }
    }

    if (movingPlatforms.movingHitbox3.intersects(player.playerHitbox)) {
        if (player.playerHitbox.top + player.playerHitbox.height >= movingPlatforms.movingHitbox3.top) {
            player.velocity = 0;
            player.yPos -= Constants::velocity - 2.5;
        }
    }
}

void Map::loadSprites() {
    if (!tilesetTexture.loadFromFile("..//res//map//tileset.png")) {
        std::cerr << "Failed to load tileset file";
    }

    if (!backgroundTexture.loadFromFile("..//res//map//back.png")) {
        std::cerr << "Failed to load background file'";
    }

    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setScale(4, 4);

    tiles.resize(10);

    // grass
    tiles[0].setTexture(tilesetTexture);
    tiles[0].setTextureRect(sf::IntRect(0, 0, 32, 32));
    tiles[0].setScale(Constants::SCALE, Constants::SCALE);

    // dirt
    tiles[1].setTexture(tilesetTexture);
    tiles[1].setTextureRect(sf::IntRect(0, 32, 32, 32));
    tiles[1].setScale(Constants::SCALE, Constants::SCALE);

    // transparent
    tiles[2] = sf::Sprite();

    tiles[0].setOrigin(0, 0);
    tiles[1].setOrigin(0, 0);
    tiles[2].setOrigin(0, 0);
}

void Map::tick(Player& player, MovingPlatforms& movingPlatforms) {
    checkCollision(player, movingPlatforms);
}

void Map::render(sf::RenderWindow& window) {
    window.draw(backgroundSprite);

    for (auto& tile : tilesOnScreen) {
        window.draw(tile);
    }

    for (auto& box : hitboxDisplayed) {
        window.draw(box);
    }
}
