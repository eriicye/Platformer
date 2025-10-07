//
// Created by ericy on 7/10/2025.
//

#include "Player.h"
#include "Constants.h"

Player::Player() {
    loadSprites();
}

void Player::loadSprites() {
    for (int i = 0; i < 6; i++) {
        if (!runTextures[i].loadFromFile("..//res//player-run-" + std::to_string(i) + Constants::fileTypePNG)) {
            std::cerr << "Failed to load images" << "\n";
        }

        runSprites[i].setTexture(runTextures[i]);
        runSprites[i].setScale(sf::Vector2f(Constants::SCALE, Constants::SCALE));
    }

    for (int i = 0; i < 4; i++) {
        if (!idleTextures[i].loadFromFile("..//res//player-idle-" + std::to_string(i) + Constants::fileTypePNG)) {
            std::cerr << "Failed to load images" << "\n";
        }

        idleSprites[i].setTexture(idleTextures[i]);
        idleSprites[i].setScale(sf::Vector2f(Constants::SCALE, Constants::SCALE));
    }
}


void Player::tick() {

}

void Player::render(sf::RenderWindow& window) {
    window.draw(idleSprites[0]);
}
