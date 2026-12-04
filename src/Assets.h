#ifndef ASSETS_H
#define ASSETS_H

#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>

#include "Zancle/Graphics/Texture.hpp"
#include "Zancle/IO/Path.hpp" // Texture.hpp only forward-declares za::Path; the std::string -> Path conversion needs this
#include "Zancle/Vocabulary/Optional.hpp"

#include "Constants.h"

// Full path of an asset, given its path relative to the res/ folder (e.g. "map/tileset.png").
inline std::string assetPath(const std::string& relativePath) {
    return std::string(Constants::RES_DIR) + relativePath;
}

// Zancle textures have no "empty" state, so loading either succeeds or the game stops with a message.
// Needs a live za::GraphicsContext (and window), so only call this after they have been created.
inline za::Texture loadTexture(const std::string& relativePath) {
    auto texture = za::Texture::loadFromFile(assetPath(relativePath));

    if (!texture.hasValue()) {
        std::cerr << "Failed to load texture: " << assetPath(relativePath) << "\n";
        std::abort();
    }

    return za::Texture{std::move(*texture)};
}

#endif //ASSETS_H
