#include "InfoDisplayer.h"

#include <ftxui/component/event.hpp>

InfoDisplayer::InfoDisplayer(shared_ptr<AssetsModel> model) : MarmotaComponent(model)  {

}

InfoDisplayer::~InfoDisplayer() = default;

Element InfoDisplayer::OnRender() {
    Elements lines;
    lines.reserve(_info.size());
    for (const auto &line: _info) {
        lines.push_back(text(line));
    }
    return vbox(std::move(lines))
           | focusPositionRelative(0.f, 1.f)
           | vscroll_indicator
           | frame
           | flex;
}

bool InfoDisplayer::OnEvent(Event event) {
    _model->get_info(_info);
    return MarmotaComponent::OnEvent(event);
}

