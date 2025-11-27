//
// Created by ericy on 7/10/2025.
//

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <SFML/Graphics.hpp>

#include "Map.h"
#include "Enemy.h"
#include "Portal.h"
#include "Lava.h"
#include "MovingPlatforms.h"

class Map;
class Lava;
class Enemy;

class Player {
public:
    Player();

    void tick(Enemy& enemy, Portal& portal);
    void render(sf::RenderWindow& window);

    void resetPosition();
    void updateHitbox();

public:
    sf::FloatRect playerHitbox;

    float xPos = 60.0f;
    float yPos = 400.0f; // 865

    float velocity = 0;
    float gravity = 0.3;

private:
    void loadSprites();

    void updateIdleAnimation();
    void updateRunAnimation();

    void detectCollision(Enemy& enemy, Portal& portal);

private:
    sf::Texture runTextures[6];
    sf::Sprite runSprites[6];

    sf::Texture idleTextures[4];
    sf::Sprite idleSprites[4];

    sf::Sprite currentSprite = idleSprites[0];

    std::string lastPressed = "right";
    float aniCounter = 0.2;

    sf::RectangleShape hitboxShape; // debugging purposes
};



#endif //PLAYER_H
