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
};



#endif //MAP_H
