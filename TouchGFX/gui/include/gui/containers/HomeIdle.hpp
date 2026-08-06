#ifndef HOMEIDLE_HPP
#define HOMEIDLE_HPP

#include <gui_generated/containers/HomeIdleBase.hpp>

class HomeIdle : public HomeIdleBase
{
public:
    HomeIdle();
    virtual ~HomeIdle() {}

    virtual void initialize();
protected:
};

#endif // HOMEIDLE_HPP
