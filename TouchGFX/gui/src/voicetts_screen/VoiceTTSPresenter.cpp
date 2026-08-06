#include <gui/voicetts_screen/VoiceTTSView.hpp>
#include <gui/voicetts_screen/VoiceTTSPresenter.hpp>

VoiceTTSPresenter::VoiceTTSPresenter(VoiceTTSView& v)
    : view(v)
{

}

void VoiceTTSPresenter::activate()
{

}

void VoiceTTSPresenter::deactivate()
{

}
void VoiceTTSPresenter::onVoicesReceived(const char voices[][32], uint8_t count)
{
    view.onVoicesReceived(voices, count);
}
