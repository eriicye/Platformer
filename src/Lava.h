//
// Created by ericy on 15/11/2025.
//

#ifndef LAVA_H
#define LAVA_H

#include <SFML/Graphics.hpp>
#include "Portal.h"

class Lava {
public:
    Lava(Portal& portal);

    void tick(Player& player);
    void render(sf::RenderWindow& window);

private:
    void loadSprite();
    void setupSprites();

private:
    float firstX = 288;
    float firstY = 488;

    float lvl3X = 512;
    float lvl4X = 416;
    float firstLvl5X = 576;
    float thirdLvl5x = 288;

    Portal& portal;

    sf::Texture lavaTexture;
    sf::Sprite lavaSprite;

    // collision
    sf::FloatRect lavaHitbox;
    std::vector<sf::FloatRect> lavaHitboxes;

    // debugging
    sf::RectangleShape hitboxShape;
    std::vector<sf::RectangleShape> hitboxShapes;
};



#endif //LAVA_H
