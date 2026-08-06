#include <gui/sensorsscreen_screen/SensorsScreenView.hpp>
#include <gui/sensorsscreen_screen/SensorsScreenPresenter.hpp>

SensorsScreenPresenter::SensorsScreenPresenter(SensorsScreenView& v)
    : view(v)
{

}

void SensorsScreenPresenter::activate()
{
}

void SensorsScreenPresenter::deactivate()
{

}

//*************** VENTILADORES *******************
void SensorsScreenPresenter::requestFan1(bool on)
{
	model->requestFan1(on);
}
void SensorsScreenPresenter::requestFan2(bool on)
{
	model->requestFan2(on);
}
void SensorsScreenPresenter::requestFan3(bool on)
{
	model->requestFan3(on);
}
