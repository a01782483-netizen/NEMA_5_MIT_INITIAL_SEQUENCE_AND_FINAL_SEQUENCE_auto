#include "dbutton.h"
#include <esp_timer.h>

// Constructor
DebouncedButton::DebouncedButton(gpio_num_t p, uint64_t debounce_us)  {
    pin = p;
    debounce_time_us = debounce_us; 
    stable_state = true;
    last_reading = true;
    pressed = false;
    old_stable_state = true;
    last_change_time = 0;
}

void DebouncedButton::init() {
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT);
    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);
    reset();
}

void DebouncedButton::reset() {
    stable_state = gpio_get_level(pin);
    last_reading = stable_state;
    last_change_time = esp_timer_get_time();
    pressed = false;
    old_stable_state = stable_state;
}

void DebouncedButton::update() {
    uint64_t now = esp_timer_get_time();
    bool reading = gpio_get_level(pin);

    if (reading != last_reading){
        last_change_time = now; 
    }

    if ((now - last_change_time) > debounce_time_us){
        if (reading != stable_state){
            old_stable_state = stable_state;
            stable_state = reading;
            if (old_stable_state == 1 && stable_state == 0) {
                pressed = true;
            }
        }
    }
    
    last_reading = reading;

}

bool DebouncedButton::isPressed() {
    return (stable_state == 0); 
    
}

bool DebouncedButton::wasPressed(){
    if(pressed){
        pressed = false;
        return true;
    } else {
        return false;
    }
    
}