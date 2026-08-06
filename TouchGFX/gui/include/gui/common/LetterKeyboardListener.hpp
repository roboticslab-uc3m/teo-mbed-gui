#ifndef LETTER_KEYBOARD_LISTENER_HPP
#define LETTER_KEYBOARD_LISTENER_HPP
#include <touchgfx/Unicode.hpp>

class LetterKeyboardListener
{
public:
    virtual ~LetterKeyboardListener() {}

    //cualquier letra, coma o punto
    virtual void onKeyPressed(touchgfx::Unicode::UnicodeChar c) = 0;
    //para del y ok
    virtual void onBackspace() = 0;
};

#endif
