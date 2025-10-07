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

private:
    void loadSprites();

private:
    sf::Texture runTextures[6];
    sf::Sprite runSprites[6];

    sf::Texture idleTextures[4];
    sf::Sprite idleSprites[4];

    float xPos = 300;
    float yPos = 300;

    float velocity = 5;
};



#endif //PLAYER_H
