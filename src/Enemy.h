//
// Created by ericy on 8/11/2025.
//

#ifndef ENEMY_H
#define ENEMY_H

#include "Zancle/Geometry/Rect2.hpp"
#include "Zancle/Graphics/RenderWindow.hpp"
#include "Zancle/Graphics/Sprite.hpp"
#include "Zancle/Graphics/Texture.hpp"

#include "Assets.h"
#include "Portal.h"

class Enemy {
public:
    Enemy();

    void tick(Portal& portal);
    void render(za::RenderWindow& window);

public:
    za::Rect2f enemyHitbox;

private:
    void loadSprites();

    void setHitbox();

private:
    float xPos = 408;
    float yPos = 606;

    float vel = 1;

    za::Texture enemyTexture = loadTexture("map/blob.png");
    za::Sprite enemySprite{};


    bool level1initialised = false;
    bool level2initialised = false;
    bool level3initialised = false;
    bool level4initialised = false;
    bool level5initialised = false;
};



#endif //ENEMY_H
