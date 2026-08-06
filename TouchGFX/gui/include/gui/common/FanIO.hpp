#ifndef FAN_IO_HPP
#define FAN_IO_HPP

#pragma once
#include <stdbool.h>

class FanIO
{
public:
	//esctritura (UI-> hardware)
	void setFan1(bool on);
	void setFan2(bool on);
	void setFan3(bool on);
};
#endif // FAN_IO_HPP
