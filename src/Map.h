#ifndef MAP_H
#define MAP_H

#include <SFML/Graphics.hpp>
#include <fstream>

#include "Player.h"

class Player;
class Portal;
class MovingPlatforms;

class Map {
public:
    Map(Portal& portal);

    void tick(Player& player, MovingPlatforms& movingPlatforms);
    void render(sf::RenderWindow& window);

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

    // sprites
    sf::Texture backgroundTexture;
    sf::Texture tilesetTexture;

    sf::Sprite backgroundSprite;

    // individual tiles
    std::vector<sf::Sprite> tiles;

    // tiles on screen
    std::vector<sf::Sprite> tilesOnScreen;

    // collision
    sf::FloatRect tileHitbox;
    std::vector<sf::FloatRect> tileHitboxes;

    // debugging
    sf::RectangleShape tileCollisionBox;
    std::vector<sf::RectangleShape> hitboxDisplayed;
};


#endif //MAP_H
