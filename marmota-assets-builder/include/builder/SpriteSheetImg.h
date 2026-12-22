#ifndef MARMOTA_ASSETS_BUILDER_SPRITESHEETIMG_H
#define MARMOTA_ASSETS_BUILDER_SPRITESHEETIMG_H

#include <filesystem>
#include <SDL_surface.h>

using namespace std;
namespace fs = std::filesystem;

class SpriteSheetImg {
public:
    SpriteSheetImg(const fs::path &path);

    ~SpriteSheetImg();

private:
    fs::path _path;
    SDL_Surface* _surface;
};


#endif //MARMOTA_ASSETS_BUILDER_SPRITESHEETIMG_H
