#ifndef MAP_H
#define MAP_H

#include <SFML/Graphics.hpp>
#include <fstream>

#include "Player.h"

class Player;

class Map {
public:
    Map();

    void tick(Player& player);
    void render(sf::RenderWindow& window);

public:
    bool playerCollision = false; // currently unused

private:
    void loadSprites();
    void loadMap(const std::string& fileName);

    void checkCollision(Player& player);

private:
    // levels
    std::fstream level1;

    // main sprites
    sf::Texture backgroundTexture;
    sf::Texture tilesetTexture;

    sf::Sprite backgroundSprite;
    sf::Sprite tilesetSprite;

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
