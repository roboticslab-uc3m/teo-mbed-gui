#ifndef DEMOSSCREENVIEW_HPP
#define DEMOSSCREENVIEW_HPP

#include <gui_generated/demosscreen_screen/DemosScreenViewBase.hpp>
#include <gui/demosscreen_screen/DemosScreenPresenter.hpp>

class DemosScreenView : public DemosScreenViewBase
{
public:
    DemosScreenView();
    virtual ~DemosScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void SetLanguageDemoEnglish();
    virtual void SetLanguageDemoSpanish();
protected:
};

#endif // DEMOSSCREENVIEW_HPP
