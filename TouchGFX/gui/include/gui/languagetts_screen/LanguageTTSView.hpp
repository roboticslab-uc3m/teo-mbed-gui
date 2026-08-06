#ifndef LANGUAGETTSVIEW_HPP
#define LANGUAGETTSVIEW_HPP

#include <gui_generated/languagetts_screen/LanguageTTSViewBase.hpp>
#include <gui/languagetts_screen/LanguageTTSPresenter.hpp>

class LanguageTTSView : public LanguageTTSViewBase
{
public:
    LanguageTTSView();
    virtual ~LanguageTTSView() {}

    virtual void setupScreen() override;
    virtual void tearDownScreen() override;

    //desde el presenter
    void onLanguagesReceived(const char languages[][32], uint8_t count);

    //virtual functions
    virtual void BotonLanguage1Pressed() override;
    virtual void BotonLanguage2Pressed() override;
    virtual void BotonLanguage3Pressed() override;
    virtual void BotonLanguage4Pressed() override;
    virtual void BotonLanguage5Pressed() override;
    virtual void BotonLanguage6Pressed() override;
    virtual void BotonLanguage7Pressed() override;
    virtual void BotonLanguage8Pressed() override;

protected:
    void selectLanguage(int index);
    //numero de idiomas que llegan del PC
    uint8_t languageCount = 0;
};

#endif // LANGUAGETTSVIEW_HPP
