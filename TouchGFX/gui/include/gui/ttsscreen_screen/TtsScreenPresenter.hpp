#ifndef TTSSCREENPRESENTER_HPP
#define TTSSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class TtsScreenView;

class TtsScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    TtsScreenPresenter(TtsScreenView& v);
    virtual ~TtsScreenPresenter() {}

    virtual void activate();
    virtual void deactivate();

    // Responses del PC
    void onSynthesizeAckReceived();
    void onSpeakingFinished();

private:
    TtsScreenPresenter();
    TtsScreenView& view;
};

#endif // TTSSCREENPRESENTER_HPP
