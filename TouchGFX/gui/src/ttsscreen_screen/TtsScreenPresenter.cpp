#include <gui/ttsscreen_screen/TtsScreenView.hpp>
#include <gui/ttsscreen_screen/TtsScreenPresenter.hpp>

TtsScreenPresenter::TtsScreenPresenter(TtsScreenView& v)
    : view(v)
{

}

void TtsScreenPresenter::activate()
{

}

void TtsScreenPresenter::deactivate()
{

}
void TtsScreenPresenter::onSynthesizeAckReceived()
{
    view.onSynthesizeAckReceived();
}

void TtsScreenPresenter::onSpeakingFinished()
{
    view.onSpeakingFinished();
}
