//
// Created by ericy on 11/10/2025.
//

#ifndef MAP_H
#define MAP_H

#include <SFML/Graphics.hpp>
#include <fstream>

class Map {
public:
    Map();

    void tick();
    void render(sf::RenderWindow& window);

private:
    void loadSprites();
    void loadMap(const std::string& fileName);

    void initialiseHitbox();

private:
    // levels
    std::fstream level1;

    // main sprites
    sf::Texture backgroundTexture;
    sf::Texture tilesetTexture;

    sf::Sprite backgroundSprite;
    sf::Sprite tilesetSprite;

    sf::Sprite transparentTile;

    // individual tiles
    std::vector<sf::Sprite> tiles;

    // tiles on screen
    std::vector<sf::Sprite> tilesOnScreen;

    // collision
    sf::FloatRect mapHitbox;
    std::vector<sf::RectangleShape> hitbox;

    sf::RectangleShape hitBox; // debugging
};



#endif //MAP_H
