//
// Created by ericy on 25/11/2025.
//

#ifndef MOVINGPLATFORMS_H
#define MOVINGPLATFORMS_H

#include <SFML/Graphics.hpp>

#include "Portal.h"

class MovingPlatforms {
public:
    MovingPlatforms(Portal& portal);

    void tick();
    void render(sf::RenderWindow& window);

public:
    // hitbox
    sf::FloatRect movingHitbox;
    sf::FloatRect movingHitbox2;
    sf::FloatRect movingHitbox3;

private:
    void setupSprite();
    void setHitbox();

private:
    Portal& portal;

    sf::Texture platformTexture;
    sf::Sprite platformSprite;

    sf::Sprite platformSprite2;
    sf::Sprite platformSprite3;

    float x = 650;
    float y = 640;

    float x2 = 875;
    float y2 = 160;

    float x3 = 160;
    float y3 = 365;

    float vel = -1;
    float vel2 = 1;
    float vel3 = -1;

    // debug
    sf::RectangleShape hitboxShape;
    sf::RectangleShape hitboxShape2;
    sf::RectangleShape hitboxShape3;
};



#endif //MOVINGPLATFORMS_H
