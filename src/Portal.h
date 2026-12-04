//
// Created by ericy on 2/11/2025.
//

#ifndef PORTAL_H
#define PORTAL_H

#include "Zancle/Geometry/Rect2.hpp"
#include "Zancle/Graphics/RenderWindow.hpp"
#include "Zancle/Graphics/Sprite.hpp"
#include "Zancle/Graphics/Texture.hpp"

#include "Assets.h"
#include "Player.h"

class Player;
class Map;

class Portal {
public:
    Portal();

    void tick(Player& player, Map& map);
    void render(za::RenderWindow& window);

public:
    za::Rect2f portalHitbox;

    int currentLevel = 1;
    bool nextLevel = false;

private:
    void initialiseSprite();
    void resetPos(int x, int y);
    void setHitbox();

private:
    int x = 32;
    int y = 36;

    za::Texture portalTexture = loadTexture("map/portal.png");
    za::Sprite portalSprite{};
};



#endif //PORTAL_H
