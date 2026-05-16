#include "JoystickADC.h"

JoystickADC::JoystickADC(SimpleADC& x, SimpleADC& y):_x(x), _y(y){
    for(int i = 0; i<2 ; i++){
        _direction[i] = false;
        _shouldMove[i] = false;
    }
}

void JoystickADC::update(){
    int x = _x.read(ADC_READ_RAW);
    int y = _y.read(ADC_READ_RAW);
    int var[2]={x,y};
    for(int i=0;i<2;i++){
        if(var[i] <= 1000){
            _direction[i] = false; 
            _shouldMove[i] = true;
        } else if(var[i] >= 3900){
            _direction[i] = true; 
            _shouldMove[i] = true;
        } else {
            _shouldMove[i] = false;
        }
    }
}

bool JoystickADC::direction(Axis axis){
    return _direction[axis];
}

bool JoystickADC::shouldMove(Axis axis){
    return _shouldMove[axis];
}