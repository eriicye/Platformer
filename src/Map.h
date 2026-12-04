#ifndef MAP_H
#define MAP_H

#include <fstream>
#include <string>
#include <vector>

#include "Zancle/Geometry/Rect2.hpp"
#include "Zancle/Graphics/RenderWindow.hpp"
#include "Zancle/Graphics/Sprite.hpp"
#include "Zancle/Graphics/Texture.hpp"

#include "Assets.h"
#include "Player.h"

class Player;
class Portal;
class MovingPlatforms;

class Map {
public:
    Map(Portal& portal);

    void tick(Player& player, MovingPlatforms& movingPlatforms);
    void render(za::RenderWindow& window);

public:
    // currently unused
    void loadMap(const std::string& one, const std::string& two, const std::string& three,
        const std::string& four, const std::string& five);

private:
    void loadSprites();

    void checkCollision(Player& player, MovingPlatforms& movingPlatforms);

private:
    // other classes
    Portal& portal;

    // textures (za::Texture has no empty state, so they are loaded where they are declared)
    za::Texture backgroundTexture = loadTexture("map/back.png");
    za::Texture tilesetTexture = loadTexture("map/tileset.png");

    // sprites
    za::Sprite backgroundSprite{};

    // individual tiles
    std::vector<za::Sprite> tiles;

    // tiles on screen
    std::vector<za::Sprite> tilesOnScreen;

    // collision
    za::Rect2f tileHitbox;
    std::vector<za::Rect2f> tileHitboxes;

};


#endif //MAP_H
