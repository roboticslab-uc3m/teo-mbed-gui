#ifndef TTSSCREENVIEW_HPP
#define TTSSCREENVIEW_HPP

#include <gui_generated/ttsscreen_screen/TtsScreenViewBase.hpp>
#include <gui/ttsscreen_screen/TtsScreenPresenter.hpp>
#include <gui/common/LetterKeyboardListener.hpp>
#include <touchgfx/Unicode.hpp>

class TtsScreenView : public TtsScreenViewBase, public LetterKeyboardListener
{
public:
    TtsScreenView();
    virtual ~TtsScreenView() {}

    virtual void setupScreen();
    virtual void tearDownScreen();

    //letterkeyboardlistener
    virtual void onKeyPressed(touchgfx::Unicode::UnicodeChar c) override;
    virtual void onBackspace()override;

    //recibe los ACK del PC (llamado desde el presenter)
    void onSynthesizeAckReceived();
    void onSpeakingFinished();

    //virtual funcitons
    virtual void BotonOKPressed() override;
    virtual void BotonStartWritingPressed() override;
    virtual void BotonContWritingPressed() override;

    static char LanguageSaved[32];
    static bool tieneIdioma;
    static char VoiceSaved[32];
    static bool tieneVoz;

private:
    void addtoTextArea(touchgfx::Unicode::UnicodeChar c);
    void backspaceTextArea();
    void clearTextArea();

    void resetScreen();
    void checkIfReadyToWrite();

    bool LanguageSelected = false;
    bool VoiceSelected = false;
};

#endif // TTSSCREENVIEW_HPP
