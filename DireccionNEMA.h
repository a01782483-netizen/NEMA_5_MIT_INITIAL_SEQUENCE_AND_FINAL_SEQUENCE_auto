#pragma once 

#include "stepmotor.h"
#include <stdint.h>


enum Direccion {
    CLOCKW_CLOCKW,
    COUNTCW_COUNTCW,
    COUNTCW_CLOCKW,
    CLOCKW_COUNTCW,
};

class DireccionNEMA {
    public:
    //Constructor
    DireccionNEMA(StepperMotorNema& leftM, StepperMotorNema& rightM);

    void resetPosition();
    void move(Direccion seq);
    void moveSteps(Direccion seq, int steps);

    void goBackX();
    void goBackY();

    int32_t getX();
    int32_t getY();
    
    private:

    StepperMotorNema& _leftM;
    StepperMotorNema& _rightM;
    
    bool leftMSeq(Direccion seq);
    bool rightMSeq(Direccion seq);
    
    int32_t _posX;
    int32_t _posY;
};