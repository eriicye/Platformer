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
    portalSprite.setPosition(x, y);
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

void Portal::resetPos(int x, int y) {
    portalSprite.setPosition(x, y);
}

void Portal::tick(Player& player, Map& map) {
    if (nextLevel) {
        currentLevel++;
        nextLevel = false;

        map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
        "..//res//levels//level04.txt", "..//res//levels//level05.txt");

        if (currentLevel == 1) {
            currentLevel = 1;
            map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
            "..//res//levels//level04.txt", "..//res//levels//level05.txt");
            resetPos(32, 36);
            setHitbox();
        }

        else if (currentLevel == 2) {
            currentLevel = 2;
            map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
            "..//res//levels//level04.txt", "..//res//levels//level05.txt");
            resetPos(98, 290);
            setHitbox();
        }

        else if (currentLevel == 3) {
            currentLevel = 3;
            map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
            "..//res//levels//level04.txt", "..//res//levels//level05.txt");
            resetPos(1140, 98);
            setHitbox();
        }

        else if (currentLevel == 4) {
            currentLevel = 4;
            map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
            "..//res//levels//level04.txt", "..//res//levels//level05.txt");
            resetPos(1140, 322);
            setHitbox();
        }

        else if (currentLevel == 5) {
            currentLevel = 5;
            map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
            "..//res//levels//level04.txt", "..//res//levels//level05.txt");
            resetPos(340, 98);
            setHitbox();
        }

        else if (currentLevel == 6) {
            exit(0);
        }

        setHitbox();
    }

    std::cout << "Current Level: " << currentLevel << "\n";

    // remove after finished game !

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) {
        currentLevel = 1;
        map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
        "..//res//levels//level04.txt", "..//res//levels//level05.txt");
        resetPos(32, 36);
        setHitbox();
    }

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)) {
        currentLevel = 2;
        map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
        "..//res//levels//level04.txt", "..//res//levels//level05.txt");
        resetPos(98, 290);
        setHitbox();
    }

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3)) {
        currentLevel = 3;
        map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
        "..//res//levels//level04.txt", "..//res//levels//level05.txt");
        resetPos(1140, 98);
        setHitbox();
    }

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4)) {
        currentLevel = 4;
        map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
        "..//res//levels//level04.txt", "..//res//levels//level05.txt");
        resetPos(1140, 322);
        setHitbox();
    }

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5)) {
        currentLevel = 5;
        map.loadMap("..//res//levels//level01.txt", "..//res//levels//level02.txt", "..//res//levels//level03.txt",
        "..//res//levels//level04.txt", "..//res//levels//level05.txt");
        resetPos(340, 98);
        setHitbox();
    }
}

void Portal::render(sf::RenderWindow& window) {
    window.draw(portalSprite);

    window.draw(hitboxShape);
}


