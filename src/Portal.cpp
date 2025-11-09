//
// Created by ericy on 2/11/2025.
//

#include "Portal.h"
#include "Constants.h"

#include <iostream>

#include "Player.h"

Portal::Portal() {
    initialiseSprite();
}

void Portal::initialiseSprite() {
    if (!portalTexture.loadFromFile("..//res//map//portal.png")) {
        std::cerr << "Failed to load in portal image";
    }

    portalSprite.setTexture(portalTexture);
    portalSprite.setPosition(32, 36);
    portalSprite.setScale(sf::Vector2f(Constants::SCALE, Constants::SCALE));

    setHitbox();
}

void Portal::setHitbox() {
    portalHitbox = portalSprite.getGlobalBounds();

    hitboxShape.setPosition(portalHitbox.left, portalHitbox.top);
    hitboxShape.setFillColor(sf::Color(255, 255, 255, 0));
    hitboxShape.setOutlineThickness(2.0f);
    hitboxShape.setOutlineColor(sf::Color::Red);
    hitboxShape.setSize(sf::Vector2f(portalHitbox.width, portalHitbox.height));
}


void Portal::tick(Player& player, Map& map) {
    if (nextLevel) {
        currentLevel++;
        nextLevel = false;
        map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt");

        std::cout << "Current Level: " << currentLevel << "\n";
    }
}

void Portal::render(sf::RenderWindow& window) {
    window.draw(portalSprite);

    window.draw(hitboxShape);
}


