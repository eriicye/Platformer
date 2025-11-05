//
// Created by ericy on 7/10/2025.
//

#ifndef CONSTANTS_H
#define CONSTANTS_H

struct Constants {
public:
    // window
    static constexpr int WIDTH = 1216;
    static constexpr int HEIGHT = 960;

    static constexpr int FPS = 60;

    static constexpr const char* TITLE = "Platformer";

    // sprites
    static constexpr const char* fileTypePNG = ".png";

    // player
    static constexpr int SCALE = 2.5;

    static constexpr float velocity = 5.0f;
};

#endif //CONSTANTS_H
