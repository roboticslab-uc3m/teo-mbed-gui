#ifndef BOTONERA_IO_HPP
#define BOTONERA_IO_HPP

#pragma once
#include <stdbool.h>

class BotoneraIO
{
public:
	//esctritura (UI-> hardware)
	void setHeadNeck(bool on);
	void setHeadCPU(bool on);
	void setLeftArm(bool on);
	void setArmsCPU(bool on);
	void setRightArm(bool on);
	void setLeftLeg(bool on);
	void setLegsCPU(bool on);
	void setRightLeg(bool on);
};
#endif // BOTONERA_IO_HPP
