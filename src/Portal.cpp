//
// Created by ericy on 2/11/2025.
//

#include "Portal.h"
#include "Constants.h"

#include <iostream>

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
}


void Portal::tick() {

}

void Portal::render(sf::RenderWindow& window) {
    window.draw(portalSprite);
}


