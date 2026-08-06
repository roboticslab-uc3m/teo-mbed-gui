#include <gui/containers/LetterKeyboard.hpp>

LetterKeyboard::LetterKeyboard()
{
}

void LetterKeyboard::initialize()
{
    LetterKeyboardBase::initialize();
}

//senders
void LetterKeyboard::sendKey(touchgfx::Unicode::UnicodeChar c)
{
	if(listener)
	{
		listener->onKeyPressed(c);
	}
}
void LetterKeyboard::sendBackspace()
{
    if (listener)
    {
        listener->onBackspace();
    }
}

//botones letras
void LetterKeyboard::BotonAPressed(){sendKey('A');}
void LetterKeyboard::BotonBPressed(){sendKey('B');}
void LetterKeyboard::BotonCPressed(){sendKey('C');}
void LetterKeyboard::BotonDPressed(){sendKey('D');}
void LetterKeyboard::BotonEPressed(){sendKey('E');}
void LetterKeyboard::BotonFPressed(){sendKey('F');}
void LetterKeyboard::BotonGPressed(){sendKey('G');}
void LetterKeyboard::BotonHPressed(){sendKey('H');}
void LetterKeyboard::BotonIPressed(){sendKey('I');}
void LetterKeyboard::BotonJPressed(){sendKey('J');}
void LetterKeyboard::BotonKPressed(){sendKey('K');}
void LetterKeyboard::BotonLPressed(){sendKey('L');}
void LetterKeyboard::BotonMPressed(){sendKey('M');}
void LetterKeyboard::BotonNPressed(){sendKey('N');}
void LetterKeyboard::BotonNNPressed(){sendKey(0x00D1);}
void LetterKeyboard::BotonOPressed(){sendKey('O');}
void LetterKeyboard::BotonPPressed(){sendKey('P');}
void LetterKeyboard::BotonQPressed(){sendKey('Q');}
void LetterKeyboard::BotonRPressed(){sendKey('R');}
void LetterKeyboard::BotonSPressed(){sendKey('S');}
void LetterKeyboard::BotonTPressed(){sendKey('T');}
void LetterKeyboard::BotonUPressed(){sendKey('U');}
void LetterKeyboard::BotonVPressed(){sendKey('V');}
void LetterKeyboard::BotonWPressed(){sendKey('W');}
void LetterKeyboard::BotonXPressed(){sendKey('X');}
void LetterKeyboard::BotonYPressed(){sendKey('Y');}
void LetterKeyboard::BotonZPressed(){sendKey('Z');}

//boton coma, space y punto
void LetterKeyboard::BotonComaPressed(){sendKey(',');}
void LetterKeyboard::BotonPuntoPressed(){sendKey('.');}
void LetterKeyboard::BotonEspacioPressed(){sendKey(' ');}

//boton del y ok
void LetterKeyboard::BotonDELPressed(){sendBackspace();}
