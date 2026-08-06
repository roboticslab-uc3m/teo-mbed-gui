#include <gui/common/FanIO.hpp>

//prueba de simulador (fake) sin hardware para asegurar que funciona
#if !defined(SIMULATOR)

extern "C" {
#include "main.h"
}

//******************* PARA HARDWARE ****************************************
static GPIO_PinState pinState(bool on)
{
    return on ? GPIO_PIN_SET : GPIO_PIN_RESET;  // active-high (On= set, Off= Reset)
}

void FanIO::setFan1(bool on)
{
    HAL_GPIO_WritePin(FAN1_GPIO_Port, FAN1_Pin, pinState(on));
}

void FanIO::setFan2(bool on)
{
    HAL_GPIO_WritePin(FAN2_GPIO_Port, FAN2_Pin, pinState(on));
}

void FanIO::setFan3(bool on)
{
    HAL_GPIO_WritePin(FAN3_GPIO_Port, FAN3_Pin, pinState(on));
}

//******************************* PARA SIMULATOR ****************************
#else

void FanIO::setFan1(bool on) {}
void FanIO::setFan2(bool on) {}
void FanIO::setFan3(bool on) {}

#endif
