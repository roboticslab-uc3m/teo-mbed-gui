#ifndef STATESCREENVIEW_HPP
#define STATESCREENVIEW_HPP

#include <gui_generated/statescreen_screen/StateScreenViewBase.hpp>
#include <gui/statescreen_screen/StateScreenPresenter.hpp>

class StateScreenView : public StateScreenViewBase
{
public:
    StateScreenView();
    virtual ~StateScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // STATESCREENVIEW_HPP
