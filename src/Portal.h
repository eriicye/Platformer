//
// Created by ericy on 2/11/2025.
//

#ifndef PORTAL_H
#define PORTAL_H

#include <SFML/Graphics.hpp>

class Portal {
public:
    Portal();

    void tick();
    void render(sf::RenderWindow& window);

private:
    void initialiseSprite();

private:
    sf::Texture portalTexture;
    sf::Sprite portalSprite;

};



#endif //PORTAL_H
