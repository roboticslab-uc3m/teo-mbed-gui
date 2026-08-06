#include <gui/common/logs/log_manager.h>
#include <string.h> // memset, strncpy

#define MAX_LOGS 80
static LogEntry buffer[MAX_LOGS];
static int head = 0;     // siguiente posición donde escribir
static int size = 0;     // número de logs válidos

static void safeCopy(char* dst, int dstSize, const char* src)
{
    if (dstSize <= 0) return;

    if (src == NULL)
    {
        dst[0] = '\0';
        return;
    }

    strncpy(dst, src, (size_t)(dstSize - 1));
    dst[dstSize - 1] = '\0';
}

void InitLog(void)
{
    head = 0;
    size = 0;
    memset(buffer, 0, sizeof(buffer));
}

void AddLog(const char* user, LogType type, const char* msg, uint32_t timestamp)
{
    LogEntry* e = &buffer[head];

    e->timestamp = timestamp;
    e->type = type;

    safeCopy(e->userName, (int)sizeof(e->userName), user ? user : "unknown");
    safeCopy(e->msg,      (int)sizeof(e->msg),      msg  ? msg  : "");

    head = (head + 1) % MAX_LOGS;

    if (size < MAX_LOGS)
    {
        size++;
    }
}

int CountLog(void)
{
    return size;
}

static int oldest_index(void)
{
    int oldest = head - size;
    while (oldest < 0) oldest += MAX_LOGS;
    return oldest;
}

const LogEntry* GetLog(int index)
{
    if (index < 0 || index >= size) return 0;

    int idx = (oldest_index() + index) % MAX_LOGS;
    return &buffer[idx];
}

static int selectedIndex = -1;

void SelectLog(int index)
{
    if (index < 0 || index >= size) selectedIndex = -1;
    else selectedIndex = index;
}

const LogEntry* GetSelectedLog(void)
{
    if (selectedIndex < 0) return 0;
    return GetLog(selectedIndex);
}
