#include <gui/containers/NumericKeyboard.hpp>

NumericKeyboard::NumericKeyboard()
{
}
void NumericKeyboard::initialize()
{
    NumericKeyboardBase::initialize();
}

//senders
void NumericKeyboard::sendKey(char c)
{
    if (listener)
    {
        listener->onKeyPressed(c);
    }
}
void NumericKeyboard::sendBackspace()
{
	if (listener)
	{
		listener->onBackspace();
	}
}
void NumericKeyboard::sendOk()
{
    if (listener)
    {
        listener->onOk();
    }
}
void NumericKeyboard::sendIncrease()
{
	if(listener)
	{
		listener->onIncrease();
	}
}
void NumericKeyboard::sendDecrease()
{
	if(listener)
	{
		listener->onDecrease();
	}
}

//botones numeros
void NumericKeyboard::Boton0Pressed(){sendKey('0');}
void NumericKeyboard::Boton1Pressed(){sendKey('1');}
void NumericKeyboard::Boton2Pressed(){sendKey('2');}
void NumericKeyboard::Boton3Pressed(){sendKey('3');}
void NumericKeyboard::Boton4Pressed(){sendKey('4');}
void NumericKeyboard::Boton5Pressed(){sendKey('5');}
void NumericKeyboard::Boton6Pressed(){sendKey('6');}
void NumericKeyboard::Boton7Pressed(){sendKey('7');}
void NumericKeyboard::Boton8Pressed(){sendKey('8');}
void NumericKeyboard::Boton9Pressed(){sendKey('9');}

//botones coma y negativo
void NumericKeyboard::BotonComaPressed(){sendKey('.');}
void NumericKeyboard::BotonNegativePressed(){sendKey('-');}

//botones del y ok
void NumericKeyboard::BotonDelPressed(){sendBackspace();}
void NumericKeyboard::BotonOKPressed(){sendOk();}

//botones increase y decrease
void NumericKeyboard::BotonIncreasePressed(){sendIncrease();}
void NumericKeyboard::BotonDecreasePressed(){sendDecrease();}
