#ifndef MAINSCREENVIEW_HPP
#define MAINSCREENVIEW_HPP

#include <gui_generated/mainscreen_screen/MainScreenViewBase.hpp>
#include <gui/mainscreen_screen/MainScreenPresenter.hpp>
#include <touchgfx/widgets/Widget.hpp>


class MainScreenView : public MainScreenViewBase
{
public:
    MainScreenView();
    virtual ~MainScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void GeneralButtonClicked() override;

    //*************MOTORES BOTONERA***************
    virtual void HeadNeckPressed() override;
    virtual void HeadCPUPressed() override;
    virtual void LeftArmPressed() override;
    virtual void ArmsCPUPressed() override;
    virtual void RightArmPressed() override;
    virtual void LeftLegPressed() override;
    virtual void LegsCPUPressed() override;
	virtual void RightLegPressed() override;

protected:
    void isGeneralClicked();

    //*************MOTORES PRUEBA***************
    //si están encendido o apagado
    bool HeadNeckRunning;
    bool HeadCPURunning;
    bool LeftArmRunning;
    bool ArmsCPURunning;
    bool RightArmRunning;
    bool LeftLegRunning;
    bool LegsCPURunning;
    bool RightLegRunning;

};

#endif // MAINSCREENVIEW_HPP
