#include "DireccionNEMA.h"

DireccionNEMA::DireccionNEMA(StepperMotorNema& leftM, StepperMotorNema& rightM): _leftM(leftM), _rightM(rightM), _posX(0), _posY(0){
}

void DireccionNEMA::resetPosition(){
    _posX = 0;
    _posY = 0;
}

void DireccionNEMA::move(Direccion seq){
    //1 clockwise, 0 counterclockwise
    bool lmotorseq = leftMSeq(seq);
    bool rmotorseq = rightMSeq(seq);

    _leftM.setDirection(lmotorseq);
    _rightM.setDirection(rmotorseq);


    bool stepsl = _leftM.stepsUpdate();
    bool stepsr = _rightM.stepsUpdate();
    
    if (stepsr&&stepsl){
        if(seq == CLOCKW_CLOCKW){
            _posX ++;
        } else if(seq == COUNTCW_COUNTCW){
            if(_posX > 0){
                _posX--;
            }
        } else if(seq == CLOCKW_COUNTCW){
            _posY ++;
        } else if(seq == COUNTCW_CLOCKW){
            if(_posY > 0){
                _posY--;
            }
        }
    }
}


void DireccionNEMA::moveSteps(Direccion seq, int steps){ 
    bool lmotorseqstep = leftMSeq(seq); 
    bool rmotorseqstep = rightMSeq(seq); 

    _leftM.setDirection(lmotorseqstep); 
    _rightM.setDirection(rmotorseqstep); 

    int leftCount  = 0;
    int rightCount = 0;

    while (leftCount < steps || rightCount < steps){ 
        if (leftCount < steps && _leftM.stepsUpdate()) { 
            leftCount++; 
        } 
        if (rightCount < steps && _rightM.stepsUpdate()) { 
            rightCount++; 
        } 
    } 

    if(seq == CLOCKW_CLOCKW){
        _posX += steps;
    } else if(seq == COUNTCW_COUNTCW){
        _posX -= steps;
        if(_posX < 0){
            _posX = 0;
        }
    } else if(seq == CLOCKW_COUNTCW ){
        _posY += steps;
    } else if(seq == COUNTCW_CLOCKW){
        _posY -= steps;
        if(_posY < 0){
            _posY = 0;
        }
    }
}

bool DireccionNEMA::leftMSeq(Direccion seq){
    if (seq == CLOCKW_CLOCKW){
        return true;
    } else if (seq == COUNTCW_COUNTCW){
        return false;
    } else if (seq == COUNTCW_CLOCKW){
        return false;
    } else if (seq == CLOCKW_COUNTCW){
        return true;
    } else {
        return false; // Por si algo no sale sabemos que es esto
    }
}

bool DireccionNEMA::rightMSeq(Direccion seq){
    if (seq == CLOCKW_CLOCKW){
        return true;
    } else if (seq == COUNTCW_COUNTCW){
        return false;
    } else if (seq == COUNTCW_CLOCKW){
        return true;
    } else if (seq == CLOCKW_COUNTCW){
        return false;
    } else {
        return false; // Por si algo no sale sabemos que es esto
    }
}

void DireccionNEMA::goBackX(){
    moveSteps(COUNTCW_COUNTCW, _posX);
}

void DireccionNEMA::goBackY(){
    moveSteps(COUNTCW_CLOCKW, _posY);
}

int32_t DireccionNEMA:: getX(){
    return _posX;
}

int32_t DireccionNEMA:: getY(){
    return _posY;
}