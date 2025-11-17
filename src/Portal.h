//
// Created by ericy on 2/11/2025.
//

#ifndef PORTAL_H
#define PORTAL_H

#include <SFML/Graphics.hpp>

#include "Player.h"

class Player;
class Map;

class Portal {
public:
    Portal();

    void tick(Player& player, Map& map);
    void render(sf::RenderWindow& window);

public:
    sf::FloatRect portalHitbox;

    int currentLevel = 1;
    bool nextLevel = false;

private:
    void initialiseSprite();
    void resetPos(int x, int y);
    void setHitbox();

private:
    int x = 32;
    int y = 36;

    sf::Texture portalTexture;
    sf::Sprite portalSprite;

    // debugging
    sf::RectangleShape hitboxShape;
};



#endif //PORTAL_H
