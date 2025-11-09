//
// Created by ericy on 8/11/2025.
//

#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>

class Enemy {
public:
    Enemy();

    void tick();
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
};



#endif //ENEMY_H
