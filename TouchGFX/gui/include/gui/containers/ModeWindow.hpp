#ifndef MODEWINDOW_HPP
#define MODEWINDOW_HPP

#include <gui_generated/containers/ModeWindowBase.hpp>
#include <touchgfx/Callback.hpp>

class ModeWindow : public ModeWindowBase
{
public:
    ModeWindow();
    virtual ~ModeWindow() {}

    virtual void initialize();

    void openToPos();
    void openToIdle();
    void close();

    //callback a la pantalla
    void setPosCallback(touchgfx::GenericCallback<>& cb)
    {
    	posCb = &cb;
    }
    void setIdleCallback(touchgfx::GenericCallback<>& cb)
    {
    	idleCb = &cb;
    }

protected:
    virtual void PosBotonModalPressed() override;
    virtual void IdleBotonModalPressed() override;

private:
    touchgfx::GenericCallback<>* posCb  = nullptr;
    touchgfx::GenericCallback<>* idleCb = nullptr;
};

#endif // MODEWINDOW_HPP
