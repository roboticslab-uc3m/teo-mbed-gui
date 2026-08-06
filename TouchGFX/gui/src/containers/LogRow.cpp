#include <gui/containers/LogRow.hpp>
#include <cstdio>
#include <cstring>


LogRow::LogRow()
{
}

void LogRow::initialize()
{
    LogRowBase::initialize();

    // IMPORTANTÍSIMO: aquí conectas tus buffers a los wildcards
    userBuf[0] = 0;
    msgBuf[0]  = 0;
    tsBuf[0]   = 0;

    TextAreaUser.setWildcard(userBuf);
    TextAreaMsg.setWildcard(msgBuf);
    TextAreaTimeStamp.setWildcard(tsBuf);

    touchgfx::Unicode::fromUTF8((const uint8_t*)"PRUEBA", msgBuf, 81);
    touchgfx::Unicode::fromUTF8((const uint8_t*)"ALBA", userBuf, 21);
    touchgfx::Unicode::fromUTF8((const uint8_t*)"123", tsBuf, 12);

    invalidate();

    // Hacemos clicable toda la fila y desactivamos el touch de los hijos
    setTouchable(true);
    scalableImage1.setTouchable(false);
    ImgLogin.setTouchable(false);
    ImgError.setTouchable(false);
    ImgWarning.setTouchable(false);
    TextAreaMsg.setTouchable(false);
    TextAreaTimeStamp.setTouchable(false);
    TextAreaUser.setTouchable(false);
}

void LogRow::setData(const LogEntry& e, int logIndex)
{
    index = logIndex;

    // iconos según tipo
    ImgLogin.setVisible(e.type == LOG_INFO);
    ImgWarning.setVisible(e.type == LOG_WARNING);
    ImgError.setVisible(e.type == LOG_ERROR);

    // Copiar strings C (arrays fijos) -> asegurar '\0' -> UnicodeChar buffers
    char safeUser[21];
    char safeMsg[81];

    std::memcpy(safeUser, e.userName, 20);
    safeUser[20] = '\0';

    std::memcpy(safeMsg, e.msg, 80);
    safeMsg[80] = '\0';

    touchgfx::Unicode::fromUTF8((const uint8_t*)safeUser, userBuf, 21);
    touchgfx::Unicode::fromUTF8((const uint8_t*)safeMsg, msgBuf, 81);


    // e.timestamp viene como HHMM (ej: 2005 => 20:05)
    unsigned long t = (unsigned long)e.timestamp;
    unsigned int hh = (unsigned int)(t / 100);
    unsigned int mm = (unsigned int)(t % 100);

    // Opcional: normaliza por si mm >= 60
    if (mm >= 60) { mm = 59; }

    char tmp[12];
    std::snprintf(tmp, sizeof(tmp), "%02u:%02u", hh, mm);
    touchgfx::Unicode::fromUTF8((const uint8_t*)tmp, tsBuf, 12);


    // refrescar textos
    TextAreaUser.invalidate();
    TextAreaMsg.invalidate();

    // este estaba auto-size en base, así que recalculamos ancho
    TextAreaTimeStamp.resizeToCurrentText();
    TextAreaTimeStamp.invalidate();

    ImgLogin.invalidate();
    ImgWarning.invalidate();
    ImgError.invalidate();

    invalidate();
}

void LogRow::handleClickEvent(const touchgfx::ClickEvent& evt)
{
    LogRowBase::handleClickEvent(evt);

    if (evt.getType() == touchgfx::ClickEvent::RELEASED)
    {
        if (index < 0) return;

        if (clickedCb && clickedCb->isValid())
        {
            clickedCb->execute(index);
        }
    }
}
