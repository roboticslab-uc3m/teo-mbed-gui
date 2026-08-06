#ifndef LOGDETAILSCREENVIEW_HPP
#define LOGDETAILSCREENVIEW_HPP

#include <gui_generated/logdetailscreen_screen/LogDetailScreenViewBase.hpp>
#include <gui/logdetailscreen_screen/LogDetailScreenPresenter.hpp>
#include <touchgfx/Unicode.hpp>

class LogDetailScreenView : public LogDetailScreenViewBase
{
public:
    LogDetailScreenView();
    virtual ~LogDetailScreenView() {}
    virtual void setupScreen()override;
    virtual void tearDownScreen();
private:
    touchgfx::Unicode::UnicodeChar userBuf[21];
    touchgfx::Unicode::UnicodeChar typeBuf[12];
    touchgfx::Unicode::UnicodeChar timeBuf[12];
    touchgfx::Unicode::UnicodeChar msgBuf[81];

    void showSelectedLog();
};

#endif // LOGDETAILSCREENVIEW_HPP
