#include <gui/logscreen_screen/LogScreenView.hpp>
#include <gui/common/FrontendApplication.hpp>

extern "C" {
#include <gui/common/logs/log_manager.h>
}

static int tickCounter = 0;
static int demoStep = 0;

LogScreenView::LogScreenView()
    : rowCb(this, &LogScreenView::onRowClicked)
{
}

void LogScreenView::setupScreen()
{
    LogScreenViewBase::setupScreen();

    // Añadimos el pool de filas al container interno del scroll
    for (int i = 0; i < MAX_VISIBLE_ROWS; i++)
    {
    	rows[i].initialize();
        rows[i].setVisible(false);
        rows[i].setClickedCallback(rowCb);
        logList.add(rows[i]);
    }
    logList.setHeight(0);
    scrollLogs.invalidate();

    refresh();
    startScrollAnimationToBottom(); // por si ya hay logs al entrar
}

void LogScreenView::tearDownScreen()
{
    LogScreenViewBase::tearDownScreen();
}

void LogScreenView::handleTickEvent()
{
    LogScreenViewBase::handleTickEvent();
    tickCounter++;

    if (tickCounter % 120 == 0) // cada 120 ticks (depende de tu tick rate)
    {
        switch (demoStep)
        {
        case 0: AddLog("Lucia", LOG_INFO, "Nuevo log de usuario", 2000); break;
        case 1: AddLog("Robot", LOG_WARNING, "Temperatura alta", 2005); break;
        case 2: AddLog("Robot", LOG_ERROR, "Sensor desconectado", 2010); break;
        default: AddLog("Robot", LOG_INFO, "Heartbeat OK", 2015); break;
        }
        demoStep++;
    }

    int c = CountLog();

    if (c != lastCount)
    {
        bool increased = (c > lastCount);
        refresh();

        // solo animamos hacia abajo si ha llegado un log nuevo
        if (increased)
        {
            startScrollAnimationToBottom();
        }
    }

    tickScrollAnimation();
}

void LogScreenView::refresh()
{
    int c = CountLog();
    lastCount = c;

    int n = c;
    if (n > MAX_VISIBLE_ROWS)
        n = MAX_VISIBLE_ROWS;

    // mostramos los últimos n logs
    int start = c - n;

    for (int i = 0; i < MAX_VISIBLE_ROWS; i++)
    {
        if (i < n)
        {
            const LogEntry* e = GetLog(start + i);
            if (e)
            {
                rows[i].setData(*e, start + i);
                rows[i].setVisible(true);
                rows[i].setPosition(0, i * ROW_H, logList.getWidth(), ROW_H);
            }
            else
            {
                rows[i].setVisible(false);
            }
        }
        else
        {
            rows[i].setVisible(false);
        }
    }

    // El límite del scroll lo marca el alto del contenido (logList)
    logList.setHeight(n * ROW_H);

    // Fuerza redraw
    scrollLogs.invalidate();
}

void LogScreenView::startScrollAnimationToBottom()
{
    int contentH = logList.getHeight();
    int maxY = contentH - scrollLogs.getHeight();
    if (maxY < 0)
        maxY = 0;

    targetScrollY = maxY;
    animatingScroll = true;
}

void LogScreenView::tickScrollAnimation()
{
    if (!animatingScroll)
        return;

    int currentY = scrollLogs.getScrolledY();
    int diff = targetScrollY - currentY;

    if (diff == 0)
    {
        animatingScroll = false;
        return;
    }

    // velocidad (ajusta a gusto)
    int step = (diff > 0) ? 8 : -8;

    // no pasarnos del target
    if (diff > 0 && step > diff) step = diff;
    if (diff < 0 && step < diff) step = diff;

    // En tu versión no existe scrollTo(). Usamos doScroll().
    // Si te baja al revés, cambia step por -step.
    scrollLogs.doScroll(0, step);
}

void LogScreenView::onRowClicked(int logIndex)
{
    if (logIndex < 0 || logIndex >= CountLog())
        return;

    SelectLog(logIndex);
    application().gotoLogDetailScreenScreenNoTransition();
}
