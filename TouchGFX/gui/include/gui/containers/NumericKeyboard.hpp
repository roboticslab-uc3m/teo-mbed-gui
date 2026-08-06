#ifndef NUMERICKEYBOARD_HPP
#define NUMERICKEYBOARD_HPP

#include <gui_generated/containers/NumericKeyboardBase.hpp>
#include <gui/common/KeyboardListener.hpp>

class NumericKeyboard : public NumericKeyboardBase
{
public:
    NumericKeyboard();
    virtual ~NumericKeyboard() {}

    virtual void initialize();
    void setListener(KeyboardListener* l)
    {
    	listener = l;
    }

protected:
    //botones numericos
    virtual void Boton0Pressed() override;
    virtual void Boton1Pressed() override;
    virtual void Boton2Pressed() override;
    virtual void Boton3Pressed() override;
    virtual void Boton4Pressed() override;
    virtual void Boton5Pressed() override;
    virtual void Boton6Pressed() override;
    virtual void Boton7Pressed() override;
    virtual void Boton8Pressed() override;
    virtual void Boton9Pressed() override;
    //boton coma y negativo
    virtual void BotonComaPressed() override;
    virtual void BotonNegativePressed() override;
    //boton del y ok
    virtual void BotonDelPressed() override;
    virtual void BotonOKPressed() override;
    //boton increase y decrease
    virtual void BotonIncreasePressed() override;
    virtual void BotonDecreasePressed() override;

private:
    KeyboardListener* listener = nullptr;

    //cualquier numero o coma o negativo
    void sendKey(char c);

    //para del y ok
    void sendBackspace();
    void sendOk();

    // para increase y decrease
    void sendIncrease();
    void sendDecrease();
};

#endif // NUMERICKEYBOARD_HPP
