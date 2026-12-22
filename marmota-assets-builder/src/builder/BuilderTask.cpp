#include "BuilderTask.h"
#include "AssetsModel.h"
#include <format>


BuilderTask::BuilderTask(shared_ptr<ftxui::App> app, shared_ptr<AssetsModel> model) : _app(app), _model(model),
    _spriteSheet(nullptr) {
}

BuilderTask::~BuilderTask() = default;

void BuilderTask::build(const vector<fs::path> &assets) {
    for (auto &asset: assets) {
        build_sprite(asset);
    }
}

void BuilderTask::build_sprite(const fs::path &asset) {
    auto root_path = asset.parent_path();
    string asset_name = asset.filename().string().substr(0, asset.filename().string().find_last_of('.'));
    string metadata_filename = asset_name + ".json";
    auto metadata_path = root_path / metadata_filename;
    log_info(std::format("parsing asset {}...", asset_name));
    parse_spritesheet(asset, metadata_path);
}

void BuilderTask::parse_spritesheet(const fs::path &asset_img, const fs::path &ase_spritesheet) {
    log_info(std::format("parsing spritesheet {}", ase_spritesheet.string()));
    try {
        _spriteSheet = make_unique<SpriteSheet>(ase_spritesheet);
    }
    catch (exception &e) {
        log_info(e.what());
    }
    log_info(std::format("loading spritesheet surface {}", asset_img.string()));
    _spriteSheet->parse(asset_img);
}

void BuilderTask::write_asset(SpriteSheet &spritesheet) {

}

void BuilderTask::log_info(const string &message) {
    _model->info(message);
    _app->PostEvent(ftxui::Event::Custom);
}
