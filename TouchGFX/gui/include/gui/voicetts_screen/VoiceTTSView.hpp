#ifndef VOICETTSVIEW_HPP
#define VOICETTSVIEW_HPP

#include <gui_generated/voicetts_screen/VoiceTTSViewBase.hpp>
#include <gui/voicetts_screen/VoiceTTSPresenter.hpp>

class VoiceTTSView : public VoiceTTSViewBase
{
public:
    VoiceTTSView();
    virtual ~VoiceTTSView() {}

    virtual void setupScreen();
    virtual void tearDownScreen();

    //desde el presenter
    void onVoicesReceived(const char voices[][32], uint8_t count);

    //virtual functions
    virtual void BotonVoice1Pressed() override;
    virtual void BotonVoice2Pressed() override;
    virtual void BotonVoice3Pressed() override;
    virtual void BotonVoice4Pressed() override;
    virtual void BotonVoice5Pressed() override;
    virtual void BotonVoice6Pressed() override;
    virtual void BotonVoice7Pressed() override;
    virtual void BotonVoice8Pressed() override;

protected:
    void selectVoice(int index);

    //numero de voces que llegan del PC
    uint8_t voiceCount = 0;
};

#endif // VOICETTSVIEW_HPP
