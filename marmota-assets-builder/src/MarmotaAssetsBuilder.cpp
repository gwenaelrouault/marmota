#include "MarmotaAssetsBuilder.h"

#include <ftxui/component/screen_interactive.hpp>

#include "AssetsBrowser.h"
#include "BuilderTask.h"
#include "InfoDisplayer.h"
#include "StatesBrowser.h"

MarmotaAssetsBuilder::MarmotaAssetsBuilder(const vector<fs::path> &assets, shared_ptr<AssetsModel> model)
    : _model(model),
      _assets(assets),
      _assets_browser(make_shared<AssetsBrowser>(model)),
      _states_browser(make_shared<StatesBrowser>(model)),
      _info_displayer(make_shared<InfoDisplayer>(model)) {
    _main_screen = Container::Horizontal({
        _assets_browser,
        _states_browser,
        _info_displayer
    });
    _events_manager = CatchEvent(_main_screen, [&](const Event &event) {
        if (event == Event::CtrlS) {
            return true;
        }
        if (event == Event::CtrlQ) {
            ScreenInteractive::Active()->Exit();
            return true;
        }
        if (event == Event::Custom) {
            _info_displayer->OnEvent(event);
            return true;
        }
        return false;
    });
}

MarmotaAssetsBuilder::~MarmotaAssetsBuilder() = default;

int MarmotaAssetsBuilder::display() const {
    auto renderer = Renderer(_events_manager, [&] {
        return hbox({
                   _assets_browser->Render() | size(WIDTH, EQUAL, 20),
                   separator(),
                   _states_browser->Render() | size(WIDTH, EQUAL, 50),
                   separator(),
                   _info_displayer->Render() | flex
               }) | flex | border;;
    });
    auto screen = make_shared<App>(ScreenInteractive::Fullscreen());
    BuilderTask task(screen, _model);
    std::thread worker([&] {
        task.build(_assets);
    });
    worker.detach();
    screen->Loop(renderer);
    worker.join();
    return 0;
}
