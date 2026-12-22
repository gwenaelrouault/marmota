//
// Created by gwen84 on 12/12/2026.
//

#ifndef MARMOTA_ASSETS_BUILDER_SPRITESHEET_H
#define MARMOTA_ASSETS_BUILDER_SPRITESHEET_H

#include <filesystem>

#include "SpriteSheetImg.h"
#include "SpriteSheetMetadata.h"
using namespace std;
namespace fs = std::filesystem;

class SpriteSheet {
public:
    SpriteSheet(const fs::path &ase_spritesheet);

    ~SpriteSheet();

    void parse(const fs::path &spritesheet);

private:
    fs::path _ase_spritesheet;
    unique_ptr<SpriteSheetMetadata> _metadata;
    unique_ptr<SpriteSheetImg> _img;
};


#endif //MARMOTA_ASSETS_BUILDER_SPRITESHEET_H
