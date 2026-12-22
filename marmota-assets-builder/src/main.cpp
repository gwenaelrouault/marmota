#include <cxxopts.hpp>
#include <string>
#include <iostream>
#include <filesystem>
#include "ftxui/component/app.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/component/mouse.hpp"
#include "ftxui/dom/canvas.hpp"
#include "ftxui/screen/color.hpp"

#include <ftxui/component/screen_interactive.hpp>
#include "MarmotaAssetsBuilder.h"
#include <thread>

#include "BuilderTask.h"

using namespace std;
namespace fs = std::filesystem;
using namespace ftxui;
using namespace std::chrono_literals;


int main(int argc, char **argv) {
    string db_name;
    vector<fs::path> assets;
    cxxopts::Options options("marmota-assets-builder", "Marmota database generator ");
    options.add_options()("i,input", "Input filename or folder", cxxopts::value<std::string>())("o,output", "Output DB filename", cxxopts::value<std::string>());
    auto result = options.parse(argc, argv);
    if (result.count("input")) {
        string input = result["input"].as<std::string>();
        filesystem::path input_path = input;
        if (input_path.extension() == ".png") {
            assets.push_back(input_path);
        }
        else if (is_directory(input_path)) {
            for (auto &entry : std::filesystem::directory_iterator{input_path}) {
                const filesystem::path& path = entry.path();
                if (path.extension().string() == ".png") {
                    assets.push_back(path);
                }
            }
        }
        else {
            return 1;
        }
    }
    if (result.count("output")) {
        db_name = result["output"].as<std::string>();
    }
    else {
        return 1;
    }
    auto model = make_shared<AssetsModel>(db_name, assets.size());
    MarmotaAssetsBuilder assets_builder(assets, model);
    return assets_builder.display();
}
