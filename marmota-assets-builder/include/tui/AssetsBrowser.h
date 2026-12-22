#ifndef MARMOTA_ASSETS_BUILDER_ASSETSBROWSER_H
#define MARMOTA_ASSETS_BUILDER_ASSETSBROWSER_H

#include <string>
#include <vector>
#include "MarmotaComponent.h"

class AssetsBrowser : public MarmotaComponent {
public:
    AssetsBrowser(shared_ptr<AssetsModel> model);

    ~AssetsBrowser() override;

    Element OnRender() override;

    bool OnEvent(Event) override;

private:
    Component _asset_selector;
    vector<string> _assets;
    int _selected_asset;
};


#endif //MARMOTA_ASSETS_BUILDER_ASSETSBROWSER_H
