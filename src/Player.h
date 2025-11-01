//
// Created by ericy on 7/10/2025.
//

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <SFML/Graphics.hpp>

class Player {
public:
    Player();

    void tick();
    void render(sf::RenderWindow& window);

public:
    sf::FloatRect playerHitbox;

private:
    void loadSprites();

    void updateIdleAnimation();
    void updateRunAnimation();

    void detectCollision();

private:
    sf::Texture runTextures[6];
    sf::Sprite runSprites[6];

    sf::Texture idleTextures[4];
    sf::Sprite idleSprites[4];

    float xPos = 60;
    float yPos = 865;

    float velocity = 5;

    sf::Sprite currentSprite = idleSprites[0];

    std::string lastPressed = "right";
    float aniCounter = 0.2;

    sf::RectangleShape hitboxShape; // debugging purposes
};



#endif //PLAYER_H
