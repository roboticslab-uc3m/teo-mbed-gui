#include <gui/languagetts_screen/LanguageTTSView.hpp>
#include <gui/languagetts_screen/LanguageTTSPresenter.hpp>

LanguageTTSPresenter::LanguageTTSPresenter(LanguageTTSView& v)
    : view(v)
{

}

void LanguageTTSPresenter::activate()
{

}

void LanguageTTSPresenter::deactivate()
{

}

void LanguageTTSPresenter::onLanguagesReceived(const char languages[][32], uint8_t count)
{
    view.onLanguagesReceived(languages, count);
}
