//
// Created by ericy on 8/11/2025.
//

#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>

#include "Portal.h"

class Enemy {
public:
    Enemy();

    void tick(Portal& portal);
    void render(sf::RenderWindow& window);

public:
    sf::FloatRect enemyHitbox;

private:
    void loadSprites();

    void setHitbox();

private:
    float xPos = 408;
    float yPos = 606;

    float vel = 1;

    sf::Texture enemyTexture;
    sf::Sprite enemySprite;

    // debugging
    sf::RectangleShape hitboxShape;

    bool level1initialised = false;
    bool level2initialised = false;
    bool level3initialised = false;
    bool level4initialised = false;
    bool level5initialised = false;
};



#endif //ENEMY_H
