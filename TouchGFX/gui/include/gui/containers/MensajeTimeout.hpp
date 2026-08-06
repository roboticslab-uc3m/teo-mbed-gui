#ifndef MENSAJETIMEOUT_HPP
#define MENSAJETIMEOUT_HPP

#include <gui_generated/containers/MensajeTimeoutBase.hpp>

class MensajeTimeout : public MensajeTimeoutBase
{
public:
    MensajeTimeout();
    virtual ~MensajeTimeout() {}

    virtual void initialize();
protected:
};

#endif // MENSAJETIMEOUT_HPP
