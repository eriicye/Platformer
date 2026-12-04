//
// Created by ericy on 15/11/2025.
//

#ifndef LAVA_H
#define LAVA_H

#include <vector>

#include "Zancle/Geometry/Rect2.hpp"
#include "Zancle/Graphics/RenderWindow.hpp"
#include "Zancle/Graphics/Sprite.hpp"
#include "Zancle/Graphics/Texture.hpp"

#include "Assets.h"
#include "Portal.h"

class Lava {
public:
    Lava(Portal& portal);

    void tick(Player& player);
    void render(za::RenderWindow& window);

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

    za::Texture lavaTexture = loadTexture("map/lava.png");
    za::Sprite lavaSprite{};

    // collision
    za::Rect2f lavaHitbox;
    std::vector<za::Rect2f> lavaHitboxes;

};



#endif //LAVA_H
