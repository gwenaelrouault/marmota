#include "AssetsBrowser.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>

AssetsBrowser::AssetsBrowser(shared_ptr<AssetsModel> model) : MarmotaComponent(model) {
    _selected_asset = 0;
    _asset_selector = Menu(&_assets, &_selected_asset);
}

AssetsBrowser::~AssetsBrowser() = default;

Element AssetsBrowser::OnRender() {
    return vbox({
        text("SPRITES") | bold,
        text(""),
        _asset_selector->Render() | size(HEIGHT, EQUAL, 30) | vscroll_indicator,
    });
}

bool AssetsBrowser::OnEvent(Event event) {
    return MarmotaComponent::OnEvent(event);
}



