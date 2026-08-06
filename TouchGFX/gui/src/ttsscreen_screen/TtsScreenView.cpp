#include <gui/ttsscreen_screen/TtsScreenView.hpp>
#include <touchgfx/Unicode.hpp>
#include <cstring>
#include <cstdio>

extern "C" {
    #include "SerialProtocol.h"
    #include "stm32f7xx_hal.h"
    extern UART_HandleTypeDef huart1;
}

char TtsScreenView::LanguageSaved[32]= {0};
bool TtsScreenView::tieneIdioma= false;
char TtsScreenView::VoiceSaved[32]= {0};
bool TtsScreenView::tieneVoz= false;

static void sendRequest(uint8_t opCode, uint8_t part_id, uint8_t joint_id,float target, const uint8_t* extra, uint8_t extra_len)
{
    uint8_t Message[FRAME_MAX_SIZE];
    uint16_t length = encodeRequest(Message, opCode, part_id, joint_id, target, request_id++, extra, extra_len);
    if (length > 0)
    {
        HAL_UART_Transmit(&huart1, Message, length, 100);
    }
}

TtsScreenView::TtsScreenView()
{
}

void TtsScreenView::setupScreen()
{
    TtsScreenViewBase::setupScreen();
    letterKeyboardTTS.setListener(this);

    letterKeyboardTTS.setVisible(false);
    boxProgress1.setVisible(false);
    SpeakingText.setVisible(false);
    Boton_OK.setVisible(false);
    BotonStartWriting.setVisible(false);
    BotonContWriting.setVisible(false);
    TextArea_TTS.setVisible(false);

    WelcomeText.setVisible(true);
    WelcomeText.invalidate();

    clearTextArea();
    LanguageSelected = false;
    VoiceSelected = false;

    if (tieneIdioma)
    {
        char texto[64] = {0};
        snprintf(texto, sizeof(texto), "Language selected: %s", LanguageSaved);
        touchgfx::Unicode::fromUTF8((uint8_t*)texto, textAreaLanguageBuffer, TEXTAREALANGUAGE_SIZE);
        textAreaLanguage.invalidate();
        LanguageSelected = true;
    }
    else
    {
        touchgfx::Unicode::fromUTF8((uint8_t*)"Language selected: -", textAreaLanguageBuffer, TEXTAREALANGUAGE_SIZE);
        textAreaLanguage.invalidate();
    }

    if (tieneVoz)
    {
        char texto[64] = {0};
        snprintf(texto, sizeof(texto), "Voice selected: %s", VoiceSaved);
        touchgfx::Unicode::fromUTF8((uint8_t*)texto, textAreaVoiceBuffer, TEXTAREAVOICE_SIZE);
        textAreaVoice.invalidate();
        VoiceSelected = true;
    }
    else
    {
        touchgfx::Unicode::fromUTF8((uint8_t*)"Voice selected: -",textAreaVoiceBuffer, TEXTAREAVOICE_SIZE);
        textAreaVoice.invalidate();
    }

    checkIfReadyToWrite();
}

void TtsScreenView::tearDownScreen()
{
    TtsScreenViewBase::tearDownScreen();
}

//comprueba si hay idioma y voz elegidos
void TtsScreenView::checkIfReadyToWrite()
{
	if(VoiceSelected && LanguageSelected)
	{
		BotonStartWriting.setVisible(true);
		BotonStartWriting.invalidate();
	}
}

//Virtual Functions

void TtsScreenView::BotonStartWritingPressed()
{
    WelcomeText.setVisible(false);
    WelcomeText.invalidate();

    BotonStartWriting.setVisible(false);
    BotonStartWriting.invalidate();

    TextArea_TTS.setVisible(true);
    TextArea_TTS.invalidate();

    TextBox_TTS.setVisible(true);
    TextBox_TTS.invalidate();

    letterKeyboardTTS.setVisible(true);
    letterKeyboardTTS.invalidate();

    Boton_OK.setVisible(true);
    Boton_OK.invalidate();
}

void TtsScreenView::BotonOKPressed()
{
    char texto[256] = {0};
    touchgfx::Unicode::toUTF8(TextArea_TTSBuffer, (uint8_t*)texto, sizeof(texto));

    uint8_t longitud = (uint8_t)strlen(texto);
    if (longitud == 0)
    {
    	return;
    }

    sendRequest(SYNTHESIZE, 0, 0, 0.0f, (uint8_t*)texto, longitud);

    letterKeyboardTTS.setVisible(false);
    letterKeyboardTTS.invalidate();

    Boton_OK.setVisible(false);
    Boton_OK.invalidate();

    TextArea_TTS.setVisible(false);
    TextArea_TTS.invalidate();
}

void TtsScreenView::BotonContWritingPressed()
{
    BotonContWriting.setVisible(false);
    BotonContWriting.invalidate();

    setupScreen();
}
// Ack recibidos
void TtsScreenView::onSynthesizeAckReceived()
{
	boxProgress1.setVisible(true);
	boxProgress1.invalidate();

    SpeakingText.setVisible(true);
    SpeakingText.invalidate();
}

void TtsScreenView::onSpeakingFinished()
{
	boxProgress1.setVisible(false);
	boxProgress1.invalidate();

    SpeakingText.setVisible(false);
    SpeakingText.invalidate();

    BotonContWriting.setVisible(true);
    BotonContWriting.invalidate();
}

//listener
void TtsScreenView::onKeyPressed(touchgfx::Unicode::UnicodeChar c)
{
	addtoTextArea(c);
}

void TtsScreenView::onBackspace()
{
    backspaceTextArea();
}

void TtsScreenView::addtoTextArea(touchgfx::Unicode::UnicodeChar c)
{
    uint16_t len = touchgfx::Unicode::strlen(TextArea_TTSBuffer);

    if (len < (TEXTAREA_TTS_SIZE - 1))
    {
        TextArea_TTSBuffer[len] = c;
        TextArea_TTSBuffer[len + 1] = 0;
        TextArea_TTS.invalidate();
    }
}

void TtsScreenView::backspaceTextArea()
{
    uint16_t len = touchgfx::Unicode::strlen(TextArea_TTSBuffer);

    if (len > 0)
    {
        TextArea_TTSBuffer[len - 1] = 0;
        TextArea_TTS.invalidate();
    }
}

void TtsScreenView::clearTextArea()
{
    TextArea_TTSBuffer[0] = 0;
    TextArea_TTS.invalidate();
}
