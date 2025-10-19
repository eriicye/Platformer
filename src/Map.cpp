//
// Created by ericy on 11/10/2025.
//

#include "Map.h"

#include <iostream>
#include <fstream>

#include "Constants.h"

Map::Map() {
    loadSprites();
    loadMap("..//res//levels//level01.txt");
    initialiseHitbox();
}

void Map::loadMap(const std::string& fileName) {
    std::ifstream level01;
    level01.open(fileName);

    float x = -32;
    float y = -32;

    std::string line;
    tilesOnScreen.clear();

    while (std::getline(level01, line)) {
        x = -32;

        for (char i : line) {
            if (i < '0' || i > '9') continue;
            int tileIndex = i - '0';
            tiles[tileIndex].setPosition(x, y);
            tilesOnScreen.push_back(tiles[tileIndex]);

            x += 32;
        }

        y += 32;
    }

    level01.close();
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

    tiles[0].setTexture(tilesetTexture);
    tiles[0].setTextureRect(sf::IntRect(0, 0, 32, 32));
    tiles[0].setScale(Constants::SCALE, Constants::SCALE);

    tiles[1].setTexture(tilesetTexture);
    tiles[1].setTextureRect(sf::IntRect(0, 32, 32, 32));
    tiles[1].setScale(Constants::SCALE, Constants::SCALE);

    tiles[2].setColor(sf::Color(255, 255, 255, 0));
    tiles[2].setTextureRect(sf::IntRect(0, 32, 32, 32));
    tiles[2].setScale(Constants::SCALE, Constants::SCALE);
}

void Map::initialiseHitbox() {
    for (float i = 0; i < 1216; i += 38.0f) { // width
        for (float j = 0; j < 960; j += 30.0f) { // height
            mapHitbox = tiles[0].getGlobalBounds();

            mapHitbox.width = i;
            mapHitbox.height = j;

            hitBox.setPosition(mapHitbox.width, mapHitbox.height);
            hitBox.setFillColor(sf::Color(255, 255, 255, 0));
            hitBox.setOutlineThickness(2.0f);
            hitBox.setOutlineColor(sf::Color::Green);
            hitBox.setSize(sf::Vector2f(mapHitbox.width, mapHitbox.height));

            hitbox.push_back(hitBox);
        }
    }
}



void Map::tick() {

}

void Map::render(sf::RenderWindow& window) {
    window.draw(backgroundSprite);

    for (auto& i : tilesOnScreen) {
        window.draw(i);
    }

    for (auto& i : hitbox) {
        window.draw(i);
    }
}