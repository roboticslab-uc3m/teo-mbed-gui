#ifndef SENSORSSCREENVIEW_HPP
#define SENSORSSCREENVIEW_HPP

#include <gui_generated/sensorsscreen_screen/SensorsScreenViewBase.hpp>
#include <gui/sensorsscreen_screen/SensorsScreenPresenter.hpp>
#include <touchgfx/widgets/TextureMapper.hpp> //para los ventiladores

class SensorsScreenView : public SensorsScreenViewBase
{
public:
    SensorsScreenView();
    virtual ~SensorsScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    //*********** VENTILADORES *****************
    virtual void handleTickEvent() override;
    virtual void Fan1Pressed() override;
    virtual void Fan2Pressed() override;
    virtual void Fan3Pressed() override;

private:
    bool updatingFromModel=false;
    //************ VENTILADORES *******************
    //si están encendido o apagado
    bool fan1Running;
    bool fan2Running;
    bool fan3Running;

    //angulo de cada ventilador
    float fan1Angle;
    float fan2Angle;
    float fan3Angle;

    //velocidad de cada ventilador
    float fan1Vel;
    float fan2Vel;
    float fan3Vel;
};

#endif // SENSORSSCREENVIEW_HPP
