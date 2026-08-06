#include <gui/voicetts_screen/VoiceTTSView.hpp>
#include <gui/ttsscreen_screen/TtsScreenView.hpp>
#include <touchgfx/Unicode.hpp>
#include <cstring>

extern "C" {
    #include "SerialProtocol.h"
    #include "stm32f7xx_hal.h"
    extern UART_HandleTypeDef huart1;
}
static const int MAX_VOICES = 8;

static void sendRequest(uint8_t opCode, uint8_t part_id, uint8_t joint_id, float target, const uint8_t* extra, uint8_t extra_len)
{
    uint8_t Message[FRAME_MAX_SIZE];
    uint16_t length = encodeRequest(Message, opCode, part_id, joint_id, target, request_id++, extra, extra_len);

    if (length > 0)
    {
    	HAL_UART_Transmit(&huart1, Message, length, 100);
    }
}

VoiceTTSView::VoiceTTSView()
{

}

void VoiceTTSView::setupScreen()
{
    VoiceTTSViewBase::setupScreen();

    BotonVoice1.setVisible(false);
    BotonVoice2.setVisible(false);
    BotonVoice3.setVisible(false);
    BotonVoice4.setVisible(false);
    BotonVoice5.setVisible(false);
    BotonVoice6.setVisible(false);
    BotonVoice7.setVisible(false);
    BotonVoice8.setVisible(false);

    NameVoice1.setVisible(false);
    NameVoice2.setVisible(false);
    NameVoice3.setVisible(false);
    NameVoice4.setVisible(false);
    NameVoice5.setVisible(false);
    NameVoice6.setVisible(false);
    NameVoice7.setVisible(false);
    NameVoice8.setVisible(false);

    sendRequest(GET_VOICE, 0, 0, 0.0f, nullptr, 0);
}

void VoiceTTSView::tearDownScreen()
{
    VoiceTTSViewBase::tearDownScreen();
}
void VoiceTTSView::onVoicesReceived(const char voices[][32], uint8_t count)
{
    voiceCount = count;
    if (voiceCount > MAX_VOICES)
    {
    	voiceCount = MAX_VOICES;
    }

    struct {
    	touchgfx::Drawable* boton;
    	touchgfx::TextAreaWithOneWildcard* textArea;
    	touchgfx::Unicode::UnicodeChar* buffer;
    	uint16_t size;
    } items[8] = {
        { &BotonVoice1, &NameVoice1, NameVoice1Buffer, NAMEVOICE1_SIZE },
        { &BotonVoice2, &NameVoice2, NameVoice2Buffer, NAMEVOICE2_SIZE },
        { &BotonVoice3, &NameVoice3, NameVoice3Buffer, NAMEVOICE3_SIZE },
        { &BotonVoice4, &NameVoice4, NameVoice4Buffer, NAMEVOICE4_SIZE },
        { &BotonVoice5, &NameVoice5, NameVoice5Buffer, NAMEVOICE5_SIZE },
        { &BotonVoice6, &NameVoice6, NameVoice6Buffer, NAMEVOICE6_SIZE },
        { &BotonVoice7, &NameVoice7, NameVoice7Buffer, NAMEVOICE7_SIZE },
        { &BotonVoice8, &NameVoice8, NameVoice8Buffer, NAMEVOICE8_SIZE },
    };

    for (int i = 0; i < 8; i++)
    {
        if (i < voiceCount)
        {
            touchgfx::Unicode::fromUTF8((const uint8_t*)voices[i], items[i].buffer, items[i].size);
            items[i].textArea->setVisible(true);
            items[i].textArea->invalidate();
            items[i].boton->setVisible(true);
            items[i].boton->invalidate();
        }
        else
        {
            items[i].textArea->setVisible(false);
            items[i].boton->setVisible(false);
        }
    }
}

void VoiceTTSView::selectVoice(int index)
{
    if (index >= voiceCount) return;

    char voice[32] = {0};
    switch (index)
    {
    case 0:
    	touchgfx::Unicode::toUTF8(NameVoice1Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    case 1:
    	touchgfx::Unicode::toUTF8(NameVoice2Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    case 2:
    	touchgfx::Unicode::toUTF8(NameVoice3Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    case 3:
    	touchgfx::Unicode::toUTF8(NameVoice4Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    case 4:
    	touchgfx::Unicode::toUTF8(NameVoice5Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    case 5:
    	touchgfx::Unicode::toUTF8(NameVoice6Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    case 6:
    	touchgfx::Unicode::toUTF8(NameVoice7Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    case 7:
    	touchgfx::Unicode::toUTF8(NameVoice8Buffer, (uint8_t*)voice, sizeof(voice));
    	break;
    default:
    	return;
    }

    uint8_t length = (uint8_t)strlen(voice);
    if (length == 0)
    {
    	return;
    }
    sendRequest(SET_VOICE, 0, 0, 0.0f, (uint8_t*)voice, length);

    strncpy(TtsScreenView::VoiceSaved, voice, 32);
    TtsScreenView::tieneVoz = true;

    application().gotoTtsScreenScreenNoTransition();
}

void VoiceTTSView::BotonVoice1Pressed()
{
	selectVoice(0);
}
void VoiceTTSView::BotonVoice2Pressed()
{
	selectVoice(1);
}
void VoiceTTSView::BotonVoice3Pressed()
{
	selectVoice(2);
}
void VoiceTTSView::BotonVoice4Pressed()
{
	selectVoice(3);
}
void VoiceTTSView::BotonVoice5Pressed()
{
	selectVoice(4);
}
void VoiceTTSView::BotonVoice6Pressed()
{
	selectVoice(5);
}
void VoiceTTSView::BotonVoice7Pressed()
{
	selectVoice(6);
}
void VoiceTTSView::BotonVoice8Pressed()
{
	selectVoice(7);
}
