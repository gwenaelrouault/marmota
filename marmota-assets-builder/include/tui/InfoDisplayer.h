#ifndef MARMOTA_ASSETS_BUILDER_INFODISPLAYER_H
#define MARMOTA_ASSETS_BUILDER_INFODISPLAYER_H

#include <string>
#include <vector>

#include "MarmotaComponent.h"

class InfoDisplayer : public MarmotaComponent {
public:
    InfoDisplayer(shared_ptr<AssetsModel> model);

    ~InfoDisplayer() override;

    Element OnRender() override;

    bool OnEvent(Event) override;

private:
    vector<string> _info;
};


#endif //MARMOTA_ASSETS_BUILDER_INFODISPLAYER_H
