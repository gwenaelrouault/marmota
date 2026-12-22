
#include "SpriteSheetImg.h"

#include <SDL_image.h>

SpriteSheetImg::SpriteSheetImg(const fs::path &path) {
    _surface = IMG_Load(path.c_str());
}

SpriteSheetImg::~SpriteSheetImg() {
    SDL_free(_surface);
}
