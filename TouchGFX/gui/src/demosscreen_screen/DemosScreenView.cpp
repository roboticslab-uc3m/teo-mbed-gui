#include <gui/demosscreen_screen/DemosScreenView.hpp>
#include <cstring>

extern "C" {
    #include "SerialProtocol.h"
    #include "stm32f7xx_hal.h"
    extern UART_HandleTypeDef huart1;
}

static void sendRequest(uint8_t opCode, uint8_t part_id, uint8_t joint_id, float target, const uint8_t *extra, uint8_t extra_len )
{
	uint8_t Message[FRAME_MAX_SIZE];
	uint16_t length= encodeRequest(Message, opCode, part_id, joint_id, target, request_id++, extra, extra_len);

	if(length > 0)
	{
		HAL_UART_Transmit(&huart1, Message, length, 100);
	}
}

DemosScreenView::DemosScreenView()
{

}

void DemosScreenView::setupScreen()
{
    DemosScreenViewBase::setupScreen();
}

void DemosScreenView::tearDownScreen()
{
    DemosScreenViewBase::tearDownScreen();
}


void DemosScreenView::SetLanguageDemoEnglish()
{
	const char language[]= "english";
	sendRequest(SET_LANGUAGE, 0, 0, 0.0f, (const uint8_t*) language, strlen(language));
}
void DemosScreenView::SetLanguageDemoSpanish()
{
	const char language[]= "spanish";
	sendRequest(SET_LANGUAGE, 0, 0, 0.0f, (const uint8_t*) language, strlen(language));
}
