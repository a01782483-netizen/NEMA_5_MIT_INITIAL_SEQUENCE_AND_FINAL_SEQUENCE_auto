#include <stdio.h>
#include <esp_task_wdt.h>
#include "stepmotor.h"
#include <esp_timer.h>
#include "SimpleADC.h"
#include "JoystickADC.h"
#include "DireccionNEMA.h"
#include "dbutton.h"

#define SAMPLE_INTERVAL 100
#define X_STEPS_CENTER 5000
#define Y_STEPS_CENTER 6000
#define INI_BUTTON GPIO_NUM_16
#define X_DEADMAN GPIO_NUM_17
#define Y_DEADMAN GPIO_NUM_18

#define STATE_TWO_DURATION  20000000 

enum State { 
    STATE_1, 
    STATE_2, 
    STATE_3, 
    STATE_4,
};

extern "C" void app_main(void) {
    // states 
    State current_state = STATE_1, last_state = STATE_1;
    bool is_new_state = true;
    int64_t state_start_time = 0;
    //int64_t lastPrintTime = 0;

    // adc 
    // int64_t lastTime = 0;
    SimpleADC readPotx;
    SimpleADC readPoty;

    esp_task_wdt_deinit();

    // define pins of the joystick x and y
    readPotx.setup(26);
    readPoty.setup(25);

    // call and intialize the Pot (x,y)
    JoystickADC myJoystick(readPotx, readPoty);


    // Stepper Motor with driver TB6600
    // Pins: 32 (Dir), 33 (Pul), | Delay: 5000 us
    StepperMotorNema myMotor(GPIO_NUM_32, GPIO_NUM_33, 1000);

    //Stepper Motor 2 with driver TMC2209 for trials
    // Pins: 27 (Dir), 14 (Pul/step)
    StepperMotorNema myMotor2(GPIO_NUM_27, GPIO_NUM_14, 1000);

    // Initialize the hardware
    myMotor.begin();
    myMotor2.begin();
    // Tell them which direction you want the motor to spin true 1 clockwise, or false 0 counterclockwise
    // myMotor.setDirection(false);

    //inicializamos la sequencia (Motor Izquierdo, Motor Derecho)
    DireccionNEMA motordirection (myMotor2, myMotor);
    
    //possible combinations of the sequence: CLOCKW_CLOCKW, COUNTCW_COUNTCW,
    //COUNTCW_CLOCKW, CLOCKW_COUNTCW.

    // intialize initial button 
    DebouncedButton botoninit (INI_BUTTON, 40000);
    botoninit.init();

    // initialize x deadman
    DebouncedButton xdeadman (X_DEADMAN, 5000);
    xdeadman.init();

    //initialize y deadman 
    DebouncedButton ydeadman (Y_DEADMAN, 5000);
    ydeadman.init();

    while (1) {
        // //adc loop code
        // int64_t now = esp_timer_get_time() / 1000;
        // int64_t deltaTime = now - lastTime;
        
        // //read ADC
        // if(deltaTime >= SAMPLE_INTERVAL) {
        //     printf("In x: %d, in y: %d\n", readPotx.read(ADC_READ_RAW), readPoty.read(ADC_READ_RAW));
        //     myJoystick.update();
        //     //Tell it which Axis you want X_AXIS, Y_AXIS

        //     lastTime += SAMPLE_INTERVAL;
        // }


        
        //initial button update
        botoninit.update();
        
        // x & y switches updated
        xdeadman.update();
        ydeadman.update();
        

        
        // state machines
        uint64_t now = esp_timer_get_time();
        // Read steps
        // if(now - lastPrintTime >= 200000){
        //     printf("X : %ld | Y: %ld \n", (long)motordirection.getX(), (long)motordirection.getY());
            
        //     lastPrintTime = now;
        // }

        switch (current_state) {
            case STATE_1:
                if (is_new_state) {
                    printf(">> [STATE 1] Waiting for 1st button press...\n");
                    botoninit.reset();
                }
                if (botoninit.wasPressed()){
                    motordirection.moveSteps(CLOCKW_CLOCKW, X_STEPS_CENTER);
                    motordirection.moveSteps(CLOCKW_COUNTCW, Y_STEPS_CENTER);
                    current_state = STATE_2;
                }
                break;

            case STATE_2:
                if (is_new_state) {
                    state_start_time = now;
                    printf(">> [STATE 2] Timer started (20 seconds)...\n");
                }
                //initial joystick update 
                myJoystick.update();

                if (now - state_start_time < STATE_TWO_DURATION) {
                    if(myJoystick.shouldMove(X_AXIS)){
                        //x left
                        if(myJoystick.direction(X_AXIS) == 0){
                            motordirection.move(COUNTCW_COUNTCW);
                        } else {
                            //x right
                            motordirection.move(CLOCKW_CLOCKW);
                        }            
                    }
        
                    if(myJoystick.shouldMove(Y_AXIS)){
                        //y UP
                        if(myJoystick.direction(Y_AXIS) == 0){
                            motordirection.move(CLOCKW_COUNTCW);
                        } else {
                            //y DOWN
                            motordirection.move(COUNTCW_CLOCKW);
                        }
                    }
                } else {
                    current_state = STATE_3;
                }
                break;

            case STATE_3:
                if (is_new_state) {
                    printf(">> [STATE 3] Return phase  X brodiiiii...\n");
                }

                motordirection.goBackX();
                current_state = STATE_4;
                
                break;

            case STATE_4:
                if (is_new_state) {
                    printf(">> [STATE 4] Return phase Y brodiiiii...\n");
                }

                motordirection.goBackY();
                
                current_state = STATE_1;
                
                break;
        }

        if(current_state != last_state) {
            last_state = current_state;
            is_new_state = true;
        } else {
            is_new_state = false;
        }   

     }
}