#include "Map.h"

#include <float.h>
#include <iostream>
#include <fstream>

#include "Constants.h"
#include "Player.h"

Map::Map() {

    // debugging - delete later
    tileCollisionBox.setOutlineColor(sf::Color::Blue);
    tileCollisionBox.setOutlineThickness(-1.0);
    tileCollisionBox.setFillColor(sf::Color::Transparent);

    loadSprites();
    loadMap("..//res//levels//level01.txt");
}

void Map::loadMap(const std::string& fileName) {
    std::ifstream level01(fileName);

    float x = 0;
    float y = 0;

    std::string line;
    tilesOnScreen.clear();

    while (std::getline(level01, line)) {
        x = 0;
        for (char i : line) {
            if (i < '0' || i > '9') continue;
            int tileIndex = i - '0';

            if (tileIndex == 0 || tileIndex == 1) {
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

void Map::checkCollision(Player& player) {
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

                // left collision - x-axis
                if (player.playerHitbox.left <= tile.left + tile.width && player.playerHitbox.left > tile.left) {
                    player.xPos += Constants::velocity;

                    std::cout << "left collision" << "\n";
                }

                // TODO CHECK IF THE Y LEVEL IS THE SAME FOR THE COLLISION TILES

            }
    }
}

void Map::loadSprites() {
    if (!tilesetTexture.loadFromFile("..//res//map//tileset.png")) {
        std::cerr << "Failed to load file";
    }

    if (!backgroundTexture.loadFromFile("..//res//map//back.png")) {
        std::cerr << "Failed to load file";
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

void Map::tick(Player& player) {
    checkCollision(player);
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
