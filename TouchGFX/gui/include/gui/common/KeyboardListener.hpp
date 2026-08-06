#ifndef KEYBOARD_LISTENER_HPP
#define KEYBOARD_LISTENER_HPP

class KeyboardListener
{
public:
    virtual ~KeyboardListener() {}
    //cualquier numero, coma o negativo
    virtual void onKeyPressed(char c) = 0;
    //para del y ok
    virtual void onBackspace() = 0;
    virtual void onOk() = 0;
    //para decrease e increase
    virtual void onDecrease()=0; //-0.01
    virtual void onIncrease()=0; //+0.01
};

#endif
