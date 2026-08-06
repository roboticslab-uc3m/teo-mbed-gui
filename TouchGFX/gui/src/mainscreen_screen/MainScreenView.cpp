#include <gui/mainscreen_screen/MainScreenView.hpp>
#include <touchgfx/Unicode.hpp>

MainScreenView::MainScreenView()
{
    HeadNeckRunning=false;
    HeadCPURunning=false;
    LeftArmRunning=false;
    ArmsCPURunning=false;
    RightArmRunning=false;
    LeftLegRunning=false;
    LegsCPURunning=false;
    RightLegRunning=false;
}

void MainScreenView::setupScreen()
{
    MainScreenViewBase::setupScreen();
    BotonGeneral.setPressed(false);
    BotonGeneral.invalidate();

    isGeneralClicked();

    HeadNeckRunning=false;
    HeadCPURunning=false;
    LeftArmRunning=false;
    ArmsCPURunning=false;
    RightArmRunning=false;
    LeftLegRunning=false;
    LegsCPURunning=false;
    RightLegRunning=false;
}

void MainScreenView::tearDownScreen()
{
    MainScreenViewBase::tearDownScreen();
}
void MainScreenView::GeneralButtonClicked()
{
	isGeneralClicked();
}
void MainScreenView::isGeneralClicked()
{
	if(BotonGeneral.getPressed()==false)
	{
		BotonRightLeg.setTouchable(false);
		BotonLegsCPU.setTouchable(false);
		BotonLeftLeg.setTouchable(false);
		BotonRightArm.setTouchable(false);
		BotonArmsCPU.setTouchable(false);
		BotonLeftArm.setTouchable(false);
		BotonHeadCPU.setTouchable(false);
		BotonNeck.setTouchable(false);

		BotonRightLeg.setPressed(false);
		BotonLegsCPU.setPressed(false);
		BotonLeftLeg.setPressed(false);
		BotonRightArm.setPressed(false);
		BotonArmsCPU.setPressed(false);
		BotonLeftArm.setPressed(false);
		BotonHeadCPU.setPressed(false);
		BotonNeck.setPressed(false);

		BotonRightLeg.setAlpha(128);
		BotonLegsCPU.setAlpha(128);
		BotonLeftLeg.setAlpha(128);
		BotonRightArm.setAlpha(128);
		BotonArmsCPU.setAlpha(128);
		BotonLeftArm.setAlpha(128);
		BotonHeadCPU.setAlpha(128);
		BotonNeck.setAlpha(128);

		BotonRightLeg.invalidate();
		BotonLegsCPU.invalidate();
		BotonLeftLeg.invalidate();
		BotonRightArm.invalidate();
		BotonArmsCPU.invalidate();
		BotonLeftArm.invalidate();
		BotonHeadCPU.invalidate();
		BotonNeck.invalidate();
	}
	else
	{
		BotonRightLeg.setTouchable(true);
		BotonLegsCPU.setTouchable(true);
		BotonLeftLeg.setTouchable(true);
		BotonRightArm.setTouchable(true);
		BotonArmsCPU.setTouchable(true);
		BotonLeftArm.setTouchable(true);
		BotonHeadCPU.setTouchable(true);
		BotonNeck.setTouchable(true);

		BotonRightLeg.setAlpha(255);
		BotonLegsCPU.setAlpha(255);
		BotonLeftLeg.setAlpha(255);
		BotonRightArm.setAlpha(255);
		BotonArmsCPU.setAlpha(255);
		BotonLeftArm.setAlpha(255);
		BotonHeadCPU.setAlpha(255);
		BotonNeck.setAlpha(255);

		BotonRightLeg.invalidate();
		BotonLegsCPU.invalidate();
		BotonLeftLeg.invalidate();
		BotonRightArm.invalidate();
		BotonArmsCPU.invalidate();
		BotonLeftArm.invalidate();
		BotonHeadCPU.invalidate();
		BotonNeck.invalidate();
	}
}


//******************* MOTORES BOTONERA **************************
void MainScreenView::HeadNeckPressed()
{
	HeadNeckRunning= BotonNeck.getPressed();
    presenter->requestHeadNeck(HeadNeckRunning); // UI->Hardware
}
void MainScreenView::HeadCPUPressed()
{
	HeadCPURunning= BotonHeadCPU.getPressed();
    presenter->requestHeadCPU(HeadCPURunning); // UI->Hardware
}
void MainScreenView::LeftArmPressed()
{
	LeftArmRunning= BotonLeftArm.getPressed();
    presenter->requestLeftArm(LeftArmRunning); // UI->Hardware
}
void MainScreenView::ArmsCPUPressed()
{
	ArmsCPURunning= BotonArmsCPU.getPressed();
    presenter->requestArmsCPU(ArmsCPURunning); // UI->Hardware
}
void MainScreenView::RightArmPressed()
{
	RightArmRunning= BotonRightArm.getPressed();
    presenter->requestRightArm(RightArmRunning); // UI->Hardware
}
void MainScreenView::LeftLegPressed()
{
	LeftLegRunning= BotonLeftLeg.getPressed();
    presenter->requestLeftLeg(LeftLegRunning); // UI->Hardware
}
void MainScreenView::LegsCPUPressed()
{
	LegsCPURunning= BotonLegsCPU.getPressed();
    presenter->requestLegsCPU(LegsCPURunning); // UI->Hardware
}

void MainScreenView::RightLegPressed()
{
	RightLegRunning= BotonRightLeg.getPressed();
    presenter->requestRightLeg(RightLegRunning); // UI->Hardware
}
