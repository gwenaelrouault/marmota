#include "SpriteSheet.h"
#include <fstream>
#include <SDL_image.h>

#include "nlohmann/json.hpp"

SpriteSheet::SpriteSheet(const fs::path &ase_spritesheet): _ase_spritesheet(ase_spritesheet), _img(nullptr) {
    _metadata = SpriteSheetMetadata::parse(ase_spritesheet);
}

SpriteSheet::~SpriteSheet() = default;

void SpriteSheet::parse(const fs::path &spritesheet) {
    _img = make_unique<SpriteSheetImg>(spritesheet);
}
