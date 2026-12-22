#include "StatesBrowser.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>


StatesBrowser::StatesBrowser(shared_ptr<AssetsModel> model) : MarmotaComponent(model)  {
    _selected_state = 0;
    _states_selector = Menu(&_states, &_selected_state);
}

StatesBrowser::~StatesBrowser() = default;

Element StatesBrowser::OnRender() {
    return vbox({
        text("STATES") | bold,
        text(""),
        _states_selector->Render() | size(HEIGHT, EQUAL, 30) | vscroll_indicator,
    });
}

bool StatesBrowser::OnEvent(Event event) {
    return MarmotaComponent::OnEvent(event);
}

