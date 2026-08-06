#ifndef LOGSCREENVIEW_HPP
#define LOGSCREENVIEW_HPP

#include <gui_generated/logscreen_screen/LogScreenViewBase.hpp>
#include <gui/logscreen_screen/LogScreenPresenter.hpp>
#include <gui/containers/LogRow.hpp>
#include <touchgfx/Callback.hpp>

class LogScreenView : public LogScreenViewBase
{
public:
    LogScreenView();
    virtual ~LogScreenView() {}

    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent() override;

private:
    static const int MAX_VISIBLE_ROWS = 60;
    static const int ROW_H = 34;   // ajusta al alto real del LogRow

    LogRow rows[MAX_VISIBLE_ROWS];
    touchgfx::Callback<LogScreenView, int> rowCb;

    int lastCount = -1;

    // animación scroll
    bool animatingScroll = false;
    int targetScrollY = 0;

    void refresh();
    void onRowClicked(int logIndex);
    void startScrollAnimationToBottom();
    void tickScrollAnimation();
};

#endif // LOGSCREENVIEW_HPP
