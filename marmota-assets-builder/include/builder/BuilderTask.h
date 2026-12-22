#ifndef MARMOTA_ASSETS_BUILDER_BUILDERTASK_H
#define MARMOTA_ASSETS_BUILDER_BUILDERTASK_H

#include <vector>
#include <filesystem>
#include <ftxui/component/app.hpp>

#include "AssetsModel.h"
#include "marmota_assets_db.h"
#include "SpriteSheet.h"
namespace fs = std::filesystem;
using namespace std;

class BuilderTask {
public:
    explicit BuilderTask(shared_ptr<ftxui::App> app, shared_ptr<AssetsModel> model);

    ~BuilderTask();

    void build(const vector<fs::path> &assets);

private:
    shared_ptr<AssetsModel> _model;
    shared_ptr<ftxui::App> _app;
    unique_ptr<SpriteSheet> _spriteSheet;

    void build_sprite(const fs::path &asset);
    void parse_spritesheet(const fs::path &asset_img, const fs::path &ase_spritesheet);
    void write_asset(SpriteSheet& spritesheet);
    void log_info(const string& message);
};


#endif //MARMOTA_ASSETS_BUILDER_BUILDERTASK_H
