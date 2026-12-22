#ifndef MARMOTA_ASSETS_BUILDER_MARMOTAASSETSBUILDER_H
#define MARMOTA_ASSETS_BUILDER_MARMOTAASSETSBUILDER_H

#include <thread>
#include <memory>
#include "ftxui/component/app.hpp"
#include "ftxui/dom/elements.hpp"// for App
#include "ftxui/component/component.hpp"
#include <filesystem>
#include "model/AssetsModel.h"


namespace fs = std::filesystem;
using namespace ftxui;
using namespace std;

class MarmotaAssetsBuilder {
public:
    MarmotaAssetsBuilder(const vector<fs::path> &assets, shared_ptr<AssetsModel> model);
    ~MarmotaAssetsBuilder();

    int display() const;
private:
    shared_ptr<AssetsModel> _model;
    vector<fs::path> _assets;
    Component _assets_browser;
    Component _states_browser;
    Component _info_displayer;
    Component _main_screen;
    Component _events_manager;
};


#endif //MARMOTA_ASSETS_BUILDER_MARMOTAASSETSBUILDER_H
