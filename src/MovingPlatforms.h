//
// Created by ericy on 25/11/2025.
//

#ifndef MOVINGPLATFORMS_H
#define MOVINGPLATFORMS_H

#include "Zancle/Geometry/Rect2.hpp"
#include "Zancle/Graphics/RenderWindow.hpp"
#include "Zancle/Graphics/Sprite.hpp"
#include "Zancle/Graphics/Texture.hpp"

#include "Assets.h"
#include "Portal.h"

class MovingPlatforms {
public:
    MovingPlatforms(Portal& portal);

    void tick();
    void render(za::RenderWindow& window);

public:
    // hitbox
    za::Rect2f movingHitbox;
    za::Rect2f movingHitbox2;
    za::Rect2f movingHitbox3;

private:
    void setupSprite();
    void setHitbox();

private:
    Portal& portal;

    za::Texture platformTexture = loadTexture("map/tileset.png");
    za::Sprite platformSprite{};

    za::Sprite platformSprite2{};
    za::Sprite platformSprite3{};

    float x = 650;
    float y = 640;

    float x2 = 875;
    float y2 = 160;

    float x3 = 160;
    float y3 = 365;

    float vel = -1;
    float vel2 = 1;
    float vel3 = -1;

};



#endif //MOVINGPLATFORMS_H
