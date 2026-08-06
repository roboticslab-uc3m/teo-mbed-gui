#ifndef VOICETTSPRESENTER_HPP
#define VOICETTSPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <stdint.h>

using namespace touchgfx;

class VoiceTTSView;

class VoiceTTSPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    VoiceTTSPresenter(VoiceTTSView& v);
    virtual ~VoiceTTSPresenter() {}

    virtual void activate();
    virtual void deactivate();

    void onVoicesReceived(const char voices[][32], uint8_t count);

private:
    VoiceTTSPresenter();
    VoiceTTSView& view;
};

#endif // VOICETTSPRESENTER_HPP
