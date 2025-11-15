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

    void tick();
    void render(sf::RenderWindow& window);

private:
    void loadSprite();

private:
    Portal portal;

    sf::Texture lavaTexture;
    sf::Sprite lavaSprite;

    sf::FloatRect lavaHitbox;

    // debugging
    sf::RectangleShape hitboxShape;
};



#endif //LAVA_H
