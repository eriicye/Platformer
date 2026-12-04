//
// Created by ericy on 7/10/2025.
//

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include <vector>

#include "Zancle/Geometry/Rect2.hpp"
#include "Zancle/Graphics/RenderWindow.hpp"
#include "Zancle/Graphics/Sprite.hpp"
#include "Zancle/Graphics/Texture.hpp"

#include "Map.h"
#include "Enemy.h"
#include "Portal.h"
#include "Lava.h"
#include "MovingPlatforms.h"

class Map;
class Lava;
class Enemy;

class Player {
public:
    Player();

    void tick(Enemy& enemy, Portal& portal);
    void render(za::RenderWindow& window);

    void resetPosition();
    void updateHitbox();

public:
    za::Rect2f playerHitbox;

    float xPos = 60.0f;
    float yPos = 400.0f; // 865

    float velocity = 0;
    float gravity = 0.3;

private:
    void loadSprites();

    void updateIdleAnimation();
    void updateRunAnimation();

    void detectCollision(Enemy& enemy, Portal& portal);

private:
    // Textures are stored in vectors (filled once, in loadSprites) because za::Texture has no empty state.
    // They are never resized afterwards, so pointers into them stay valid.
    std::vector<za::Texture> runTextures;
    za::Sprite runSprites[6]{};

    std::vector<za::Texture> idleTextures;
    za::Sprite idleSprites[4]{};

    // Sprites no longer know their texture, so remember which one goes with the current sprite.
    za::Sprite currentSprite{};
    const za::Texture* currentTexture = nullptr;

    std::string lastPressed = "right";
    float aniCounter = 0.2;

};



#endif //PLAYER_H
