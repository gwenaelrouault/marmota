#ifndef MARMOTA_ASSETS_BUILDER_STATESBROWSER_H
#define MARMOTA_ASSETS_BUILDER_STATESBROWSER_H

#include <string>
#include <vector>
#include "MarmotaComponent.h"


class StatesBrowser : public MarmotaComponent  {
public:
    StatesBrowser(shared_ptr<AssetsModel> model);
    ~StatesBrowser() override;

    Element OnRender() override;

    bool OnEvent(Event) override;

private:
    Component _states_selector;
    vector<string> _states;
    int _selected_state;
};


#endif //MARMOTA_ASSETS_BUILDER_STATESBROWSER_H
