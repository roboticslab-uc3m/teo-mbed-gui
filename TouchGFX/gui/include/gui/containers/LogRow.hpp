#ifndef LOGROW_HPP
#define LOGROW_HPP

#include <gui_generated/containers/LogRowBase.hpp>
#include <touchgfx/events/ClickEvent.hpp>
#include <touchgfx/Callback.hpp>
#include <touchgfx/Unicode.hpp>

#include <gui/common/logs/log_manager.h>

class LogRow : public LogRowBase
{
public:
    LogRow();
    virtual ~LogRow() {}

    virtual void initialize() override;

    void setData(const LogEntry& e, int logIndex);

    void setClickedCallback(touchgfx::GenericCallback<int>& cb)
    {
        clickedCb = &cb;
    }

    virtual void handleClickEvent(const touchgfx::ClickEvent& evt) override;

private:
    int index = -1;
    touchgfx::GenericCallback<int>* clickedCb = nullptr;

    // Buffers para los TextAreaWithOneWildcard (UnicodeChar!)
    touchgfx::Unicode::UnicodeChar userBuf[21];   // 20 + '\0'
    touchgfx::Unicode::UnicodeChar msgBuf[81];    // 80 + '\0'
    touchgfx::Unicode::UnicodeChar tsBuf[12];     // timestamp hasta 10 dígitos + '\0'
};

#endif // LOGROW_HPP
