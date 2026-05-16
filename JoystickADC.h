#pragma once

#include "SimpleADC.h"

enum Axis {
    X_AXIS, 
    Y_AXIS,
};

class JoystickADC {
    public:
    //Constructor
    JoystickADC(SimpleADC& x, SimpleADC& y);

    void update();
    //esta direction no te da la direccion del motor, si no que mas bien lo que te dice es en el 
    //eje x,y si se mueve y si (de frente el pot) a la izquierda manda un 0 y a la derecha
    //un 1 esto lo ocuparemos para poder despues en otro header tenerlo por separado la direccion.
    bool direction(Axis axis);
    bool shouldMove(Axis axis);

    private:
    SimpleADC& _x;
    SimpleADC& _y;

    bool _direction[2];
    bool _shouldMove[2];
};