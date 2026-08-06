#include <gui/common/BotoneraIO.hpp>

//prueba de simulador (fake) sin hardware para asegurar que funciona
#if !defined(SIMULATOR)

extern "C" {
#include "main.h"
}

static GPIO_PinState pinState(bool on)
{
    return on ? GPIO_PIN_SET : GPIO_PIN_RESET;  // active-high (On= set, Off= Reset)
}

//**************** PARA HARDWARE ******************************
void BotoneraIO::setHeadNeck(bool on)
{
    HAL_GPIO_WritePin(CABEZA_CUELLO_GPIO_Port, CABEZA_CUELLO_Pin, pinState(on));
}
void BotoneraIO::setHeadCPU(bool on)
{
    HAL_GPIO_WritePin(CPU_CABEZA_GPIO_Port, CPU_CABEZA_Pin, pinState(on));
}
void BotoneraIO::setLeftArm(bool on)
{
    HAL_GPIO_WritePin(BRAZO_IZQUIERDO_GPIO_Port, BRAZO_IZQUIERDO_Pin, pinState(on));
}
void BotoneraIO::setArmsCPU(bool on)
{
    HAL_GPIO_WritePin(CPU_MANIPULACION_GPIO_Port, CPU_MANIPULACION_Pin, pinState(on));
}
void BotoneraIO::setRightArm(bool on)
{
    HAL_GPIO_WritePin(BRAZO_DERECHO_GPIO_Port, BRAZO_DERECHO_Pin, pinState(on));
}
void BotoneraIO::setLeftLeg(bool on)
{
    HAL_GPIO_WritePin(PIERNA_IZQUIERDA_GPIO_Port, PIERNA_IZQUIERDA_Pin, pinState(on));
}
void BotoneraIO::setLegsCPU(bool on)
{
    HAL_GPIO_WritePin(CPU_LOCOMOCION_GPIO_Port, CPU_LOCOMOCION_Pin, pinState(on));
}
void BotoneraIO::setRightLeg(bool on)
{
    HAL_GPIO_WritePin(PIERNA_DERECHA_GPIO_Port, PIERNA_DERECHA_Pin, pinState(on));
}

//******************************* PARA SIMULATOR ****************************

#else
void BotoneraIO::setHeadNeck(bool on){}
void BotoneraIO::setHeadCPU(bool on){}
void BotoneraIO::setLeftArm(bool on){}
void BotoneraIO::setArmsCPU(bool on){}
void BotoneraIO::setRightArm(bool on){}
void BotoneraIO::setLeftLeg(bool on){}
void BotoneraIO::setLegsCPU(bool on){}
void BotoneraIO::setRightLeg(bool on){}

#endif
