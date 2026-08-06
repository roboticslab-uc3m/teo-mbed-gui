#ifndef LANGUAGETTSPRESENTER_HPP
#define LANGUAGETTSPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <stdint.h>

using namespace touchgfx;

class LanguageTTSView;

class LanguageTTSPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    LanguageTTSPresenter(LanguageTTSView& v);
    virtual ~LanguageTTSPresenter() {}

    virtual void activate();
    virtual void deactivate();

    void onLanguagesReceived(const char languages[][32], uint8_t count);

private:
    LanguageTTSPresenter();
    LanguageTTSView& view;
};

#endif // LANGUAGETTSPRESENTER_HPP
