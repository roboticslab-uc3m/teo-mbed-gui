#include <gui/languagetts_screen/LanguageTTSView.hpp>
#include <gui/ttsscreen_screen/TtsScreenView.hpp>
#include <touchgfx/Unicode.hpp>
#include <cstring>

extern "C" {
    #include "SerialProtocol.h"
    #include "stm32f7xx_hal.h"
    extern UART_HandleTypeDef huart1;
}
static const int MAX_LANGUAGES = 8;

static void sendRequest(uint8_t opCode, uint8_t part_id, uint8_t joint_id, float target, const uint8_t* extra, uint8_t extra_len)
{
    uint8_t Message[FRAME_MAX_SIZE];
    uint16_t length = encodeRequest(Message, opCode, part_id, joint_id, target, request_id++, extra, extra_len);

    if (length > 0)
    {
    	HAL_UART_Transmit(&huart1, Message, length, 100);
    }
}

LanguageTTSView::LanguageTTSView()
{
}

void LanguageTTSView::setupScreen()
{
    LanguageTTSViewBase::setupScreen();

    BotonLanguage1.setVisible(false);
    BotonLanguage2.setVisible(false);
    BotonLanguage3.setVisible(false);
    BotonLanguage4.setVisible(false);
    BotonLanguage5.setVisible(false);
    BotonLanguage6.setVisible(false);
    BotonLanguage7.setVisible(false);
    BotonLanguage8.setVisible(false);

    NameLanguage1.setVisible(false);
    NameLanguage2.setVisible(false);
    NameLanguage3.setVisible(false);
    NameLanguage4.setVisible(false);
    NameLanguage5.setVisible(false);
    NameLanguage6.setVisible(false);
    NameLanguage7.setVisible(false);
    NameLanguage8.setVisible(false);

    //pedir idiomas al PC
    sendRequest(GET_LANGUAGE, 0, 0, 0.0f, nullptr, 0);
}

void LanguageTTSView::tearDownScreen()
{
    LanguageTTSViewBase::tearDownScreen();
}

void LanguageTTSView::onLanguagesReceived(const char languages[][32], uint8_t count)
{
	languageCount= count;
	if(languageCount > MAX_LANGUAGES)
	{
		languageCount=MAX_LANGUAGES;
	}

	struct
	{
		touchgfx::Drawable* boton;
		touchgfx::TextAreaWithOneWildcard* textArea;
		touchgfx::Unicode::UnicodeChar* buffer;
		uint16_t size;

	} items[8] = {
			{ &BotonLanguage1, &NameLanguage1, NameLanguage1Buffer, NAMELANGUAGE1_SIZE },
	        { &BotonLanguage2, &NameLanguage2, NameLanguage2Buffer, NAMELANGUAGE2_SIZE },
	        { &BotonLanguage3, &NameLanguage3, NameLanguage3Buffer, NAMELANGUAGE3_SIZE },
	        { &BotonLanguage4, &NameLanguage4, NameLanguage4Buffer, NAMELANGUAGE4_SIZE },
	        { &BotonLanguage5, &NameLanguage5, NameLanguage5Buffer, NAMELANGUAGE5_SIZE },
	        { &BotonLanguage6, &NameLanguage6, NameLanguage6Buffer, NAMELANGUAGE6_SIZE },
	        { &BotonLanguage7, &NameLanguage7, NameLanguage7Buffer, NAMELANGUAGE7_SIZE },
	        { &BotonLanguage8, &NameLanguage8, NameLanguage8Buffer, NAMELANGUAGE8_SIZE },
	};

    for (int i = 0; i < 8; i++)
    {
        if (i < languageCount)
        {
            touchgfx::Unicode::fromUTF8((const uint8_t*)languages[i], items[i].buffer, items[i].size);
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
void LanguageTTSView::selectLanguage(int index)
{
    if (index >= languageCount)
    {
    	return;
    }
    char LanguageName[32] = {0}; // leer el nombre del buffer y mandarlo como SET_LANGUAGE
    switch (index)
    {
    case 0:
    	touchgfx::Unicode::toUTF8(NameLanguage1Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    case 1:
    	touchgfx::Unicode::toUTF8(NameLanguage2Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    case 2:
    	touchgfx::Unicode::toUTF8(NameLanguage3Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    case 3:
    	touchgfx::Unicode::toUTF8(NameLanguage4Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    case 4:
    	touchgfx::Unicode::toUTF8(NameLanguage5Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    case 5:
    	touchgfx::Unicode::toUTF8(NameLanguage6Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    case 6:
    	touchgfx::Unicode::toUTF8(NameLanguage7Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    case 7:
    	touchgfx::Unicode::toUTF8(NameLanguage8Buffer, (uint8_t*)LanguageName, sizeof(LanguageName));
    	break;
    default:
    	return;
    }

    uint8_t length = (uint8_t)strlen(LanguageName);
    if (length == 0)
    {
    	return;
    }
    sendRequest(SET_LANGUAGE, 0, 0, 0.0f, (uint8_t*)LanguageName, length);

    strncpy(TtsScreenView::LanguageSaved, LanguageName, 32);
    TtsScreenView::tieneIdioma = true;

    application().gotoTtsScreenScreenNoTransition();
}

void LanguageTTSView::BotonLanguage1Pressed()
{
	selectLanguage(0);
}
void LanguageTTSView::BotonLanguage2Pressed()
{
	selectLanguage(1);
}
void LanguageTTSView::BotonLanguage3Pressed()
{
	selectLanguage(2);
}
void LanguageTTSView::BotonLanguage4Pressed()
{
	selectLanguage(3);
}
void LanguageTTSView::BotonLanguage5Pressed()
{
	selectLanguage(4);
}
void LanguageTTSView::BotonLanguage6Pressed()
{
	selectLanguage(5);
}
void LanguageTTSView::BotonLanguage7Pressed()
{
	selectLanguage(6);
}
void LanguageTTSView::BotonLanguage8Pressed()
{
	selectLanguage(7);
}
