#include <gui/sensorsscreen_screen/SensorsScreenView.hpp>
#include <touchgfx/Unicode.hpp>

//********************** MOVIMIENTO DE VENTILADORES ********************
static constexpr float TWO_PI= 6.283185307f; //2pi rad es 1 vuelta completa y se usa para evitar que el ángulo crenzca a infinito

//valores iniciales
SensorsScreenView::SensorsScreenView()
{
    fan1Running= false;
    fan2Running= false;
    fan3Running= false;
    fan1Angle= 0.0f;
    fan2Angle= 0.0f;
    fan3Angle= 0.0f;
    fan1Vel= 0.2f;
    fan2Vel= 0.2f;
    fan3Vel= 0.2f;
}

void SensorsScreenView::setupScreen()
{
    SensorsScreenViewBase::setupScreen();

    //recoge el estado del ventilador al encender la pantalla
    fan1Running = false;
    fan2Running = false;
    fan3Running = false;
}

void SensorsScreenView::tearDownScreen()
{
    SensorsScreenViewBase::tearDownScreen();
}

void SensorsScreenView::Fan1Pressed()
{
    fan1Running= BotonFan1.getPressed();
    presenter->requestFan1(fan1Running); // UI->Hardware

    if (!fan1Running)
    {
        fan1Angle = 0.0f;
        FanDrawing1.setZAngle(0.0f);
        FanDrawing1.invalidate();
    }
}
void SensorsScreenView::Fan2Pressed()
{
	fan2Running= BotonFan2.getPressed();
	presenter->requestFan2(fan2Running);

    if (!fan2Running)
    {
        fan2Angle = 0.0f;
        FanDrawing2.setZAngle(0.0f);
        FanDrawing2.invalidate();
    }
}
void SensorsScreenView::Fan3Pressed()
{
	fan3Running= BotonFan3.getPressed();
	presenter->requestFan3(fan3Running);

    if (!fan3Running)
    {
        fan3Angle = 0.0f;
        FanDrawing3.setZAngle(0.0f);
        FanDrawing3.invalidate();
    }
}

//movimiento de rotacion de los ventiladores (como funcionan las imagenes)
void SensorsScreenView::handleTickEvent()
{
    if(fan1Running)
    {
    	fan1Angle += fan1Vel;
    	if (fan1Angle >= TWO_PI)
    	{
    		fan1Angle -= TWO_PI;
    	}
    	FanDrawing1.setZAngle(fan1Angle);
    	FanDrawing1.invalidate();
    }
    if(fan2Running)
    {
    	fan2Angle += fan2Vel;
    	if (fan2Angle >= TWO_PI)
    	{
    		fan2Angle -= TWO_PI;
    	}
    	FanDrawing2.setZAngle(fan2Angle);
    	FanDrawing2.invalidate();
    }
    if(fan3Running)
    {
    	fan3Angle += fan3Vel;
    	if (fan3Angle >= TWO_PI)
    	{
    		fan3Angle -= TWO_PI;
    	}
    	FanDrawing3.setZAngle(fan3Angle);
    	FanDrawing3.invalidate();
    }
}

//**************** SENSORES DE TEMP Y CORRIENTE ********************
