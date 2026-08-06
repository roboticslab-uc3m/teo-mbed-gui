#include <gui/mainscreen_screen/MainScreenView.hpp>
#include <gui/mainscreen_screen/MainScreenPresenter.hpp>

MainScreenPresenter::MainScreenPresenter(MainScreenView& v)
    : view(v)
{

}

void MainScreenPresenter::activate()
{

}

void MainScreenPresenter::deactivate()
{

}

//**************PRUEBA MOTORES*********************
void  MainScreenPresenter::requestHeadNeck(bool on)
{
	model->requestHeadNeck(on);
}
void  MainScreenPresenter::requestHeadCPU(bool on)
{
	model->requestHeadCPU(on);
}
void  MainScreenPresenter::requestLeftArm(bool on)
{
	model->requestLeftArm(on);
}
void  MainScreenPresenter::requestArmsCPU(bool on)
{
	model->requestArmsCPU(on);
}
void  MainScreenPresenter::requestRightArm(bool on)
{
	model->requestRightArm(on);
}
void  MainScreenPresenter::requestLeftLeg(bool on)
{
	model->requestLeftLeg(on);
}
void  MainScreenPresenter::requestLegsCPU(bool on)
{
	model->requestLegsCPU(on);
}
void  MainScreenPresenter::requestRightLeg(bool on)
{
	model->requestRightLeg(on);
}
