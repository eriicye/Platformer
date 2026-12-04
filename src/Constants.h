//
// Created by ericy on 7/10/2025.
//

#ifndef CONSTANTS_H
#define CONSTANTS_H

struct Constants {
public:
    // window
    static constexpr unsigned int WIDTH = 1216;
    static constexpr unsigned int HEIGHT = 960;

    static constexpr int FPS = 60;

    static constexpr const char* TITLE = "Platformer";

    // assets (relative to the working directory; embedded at "res/" in the web build)
    static constexpr const char* RES_DIR = "res/";

    // sprites
    static constexpr const char* fileTypePNG = ".png";

    // player
    // Was written as `2.5` but stored in an int, so the game has always run with a scale of 2 (the hitbox
    // offsets are tuned for it). Spelled out as 2 to keep behaviour identical and silence the compiler warning.
    static constexpr int SCALE = 2;
    static constexpr float SCALE_F = static_cast<float>(SCALE);

    static constexpr float velocity = 5.0f;
};

#endif //CONSTANTS_H
