#ifndef LOG_MANAGER_H
#define LOG_MANAGER_H


#include <stdint.h>
#include <stdbool.h> //tipo bool para C
#include <string.h>

// para incluir el .h desde c++ (evita errores de linker)
#ifdef __cplusplus
extern "C" {
#endif

//tipo: info, warning o error (lista enumerada)
typedef enum
{
    LOG_INFO = 0,
    LOG_WARNING = 1,
    LOG_ERROR = 2
} LogType;

// estructura del log
typedef struct
{
    uint32_t timestamp;   // cuando se ha producido el log
    LogType type;
    char userName[20];
    char msg[80];
} LogEntry;

void InitLog(void); //vacía el buffer, inicializa el sistema
void AddLog(const char* user, LogType type, const char* msg, uint32_t timestamp); //añadir log
int CountLog(void); //devuelve numero de logs guardados
const LogEntry* GetLog(int index); // el 0 es es mas antiguo
void SelectLog(int index); //indice seleccionado
const LogEntry* GetSelectedLog(void);  // devuelve el seleccionado (el del click)

//filtros
//añadir...

#ifdef __cplusplus
}
#endif

#endif
