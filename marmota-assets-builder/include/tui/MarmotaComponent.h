//
// Created by gwen84 on 18/12/2026.
//

#ifndef MARMOTA_ASSETS_BUILDER_MARMOTACOMPONENT_H
#define MARMOTA_ASSETS_BUILDER_MARMOTACOMPONENT_H


#include <ftxui/component/component_base.hpp>
#include "AssetsModel.h"

using namespace std;
using namespace ftxui;

class MarmotaComponent : public ComponentBase {
    public:
    MarmotaComponent(shared_ptr<AssetsModel> model);
    ~MarmotaComponent() override;
protected:
    shared_ptr<AssetsModel> _model;
};


#endif //MARMOTA_ASSETS_BUILDER_MARMOTACOMPONENT_H
