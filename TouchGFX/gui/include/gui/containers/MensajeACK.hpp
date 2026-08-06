#ifndef MENSAJEACK_HPP
#define MENSAJEACK_HPP

#include <gui_generated/containers/MensajeACKBase.hpp>

class MensajeACK : public MensajeACKBase
{
public:
    MensajeACK();
    virtual ~MensajeACK() {}

    virtual void initialize();
protected:
};

#endif // MENSAJEACK_HPP
