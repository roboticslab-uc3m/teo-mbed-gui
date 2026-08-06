#ifndef LETTERKEYBOARD_HPP
#define LETTERKEYBOARD_HPP

#include <gui_generated/containers/LetterKeyboardBase.hpp>
#include <gui/common/LetterKeyboardListener.hpp>
#include <touchgfx/Unicode.hpp>

class LetterKeyboard : public LetterKeyboardBase
{
public:
    LetterKeyboard();
    virtual ~LetterKeyboard() {}

    virtual void initialize();

    void setListener(LetterKeyboardListener* l)
    {
        listener = l;
    }
protected:
    //botones letras
    virtual void BotonAPressed() override;
    virtual void BotonBPressed() override;
    virtual void BotonCPressed() override;
    virtual void BotonDPressed() override;
    virtual void BotonEPressed() override;
    virtual void BotonFPressed() override;
    virtual void BotonGPressed() override;
    virtual void BotonHPressed() override;
    virtual void BotonIPressed() override;
    virtual void BotonJPressed() override;
    virtual void BotonKPressed() override;
    virtual void BotonLPressed() override;
    virtual void BotonMPressed() override;
    virtual void BotonNPressed() override;
    virtual void BotonNNPressed() override;
    virtual void BotonOPressed() override;
    virtual void BotonPPressed() override;
    virtual void BotonQPressed() override;
    virtual void BotonRPressed() override;
    virtual void BotonSPressed() override;
    virtual void BotonTPressed() override;
    virtual void BotonUPressed() override;
    virtual void BotonVPressed() override;
    virtual void BotonWPressed() override;
    virtual void BotonXPressed() override;
    virtual void BotonYPressed() override;
    virtual void BotonZPressed() override;

    //boton coma, espacio y punto
    virtual void BotonComaPressed() override;
    virtual void BotonPuntoPressed() override;
    virtual void BotonEspacioPressed()override;
    //boton del y ok
    virtual void BotonDELPressed() override;

private:
    LetterKeyboardListener* listener = nullptr;

    //cualquier letra o coma o negativo
    void sendKey(touchgfx::Unicode::UnicodeChar c);

    //para del y ok
    void sendBackspace();
};

#endif // LETTERKEYBOARD_HPP
