#include <gui/logdetailscreen_screen/LogDetailScreenView.hpp>
#include <cstdio>
#include <cstring>

extern "C" {
#include <gui/common/logs/log_manager.h>
}

LogDetailScreenView::LogDetailScreenView()
{

}

void LogDetailScreenView::setupScreen()
{
    LogDetailScreenViewBase::setupScreen();

    // Conectar buffers a los wildcards (los nombres deben coincidir con los TextAreas que creaste)
    txtUserVal.setWildcard(userBuf);
    txtTypeVal.setWildcard(typeBuf);
    txtTimeVal.setWildcard(timeBuf);
    txtMsgVal.setWildcard(msgBuf);

    // inicializa vacíos
    userBuf[0] = 0; typeBuf[0] = 0; timeBuf[0] = 0; msgBuf[0] = 0;

    showSelectedLog();
}

void LogDetailScreenView::tearDownScreen()
{
    LogDetailScreenViewBase::tearDownScreen();
}

void LogDetailScreenView::showSelectedLog()
{
	const LogEntry* e = GetSelectedLog();

    if (!e)
    {
        touchgfx::Unicode::fromUTF8((const uint8_t*)"", userBuf, 21);
        touchgfx::Unicode::fromUTF8((const uint8_t*)"", typeBuf, 12);
        touchgfx::Unicode::fromUTF8((const uint8_t*)"", timeBuf, 12);
        touchgfx::Unicode::fromUTF8((const uint8_t*)"No log selected", msgBuf, 81);
        invalidate();
        return;
    }

    // User (LogEntry tiene char[20], aseguramos '\0')
    char safeUser[21];
    std::memcpy(safeUser, e->userName, 20);
    safeUser[20] = '\0';
    touchgfx::Unicode::fromUTF8((const uint8_t*)safeUser, userBuf, 21);

    // Msg (char[80])
    char safeMsg[81];
    std::memcpy(safeMsg, e->msg, 80);
    safeMsg[80] = '\0';
    touchgfx::Unicode::fromUTF8((const uint8_t*)safeMsg, msgBuf, 81);

    // Type
    const char* typeStr = (e->type == LOG_INFO) ? "INFO" :
                          (e->type == LOG_WARNING) ? "WARNING" :
                          (e->type == LOG_ERROR) ? "ERROR" : "UNKNOWN";
    touchgfx::Unicode::fromUTF8((const uint8_t*)typeStr, typeBuf, 12);

    // Time HHMM -> HH:MM (igual que en LogRow)
    unsigned long t = (unsigned long)e->timestamp;
    unsigned int hh = (unsigned int)(t / 100);
    unsigned int mm = (unsigned int)(t % 100);
    if (mm >= 60) { mm = 59; }

    char tmp[12];
    std::snprintf(tmp, sizeof(tmp), "%02u:%02u", hh, mm);
    touchgfx::Unicode::fromUTF8((const uint8_t*)tmp, timeBuf, 12);

    // Redibuja
    txtUserVal.invalidate();
    txtTypeVal.invalidate();
    txtTimeVal.invalidate();
    txtMsgVal.invalidate();
}
