
//lab 11 add “end”

#define F_CPU 20000000UL
#define del_time 1500
#include <avr/io.h>
#include<util/delay.h>

#include "function.h"

#include <xc.h>


float measure_current (void)
{
    float volt;
    float current;
    // set ADC
    ADC0_CTRLC = 0b01000011;		// small cap, Vref reference, prescale 16
    ADC0_MUXPOS = 0b00001100;		// select AIN12 to measure current
    ADC0_COMMAND = 0b00000001;		// start conversion
    while (ADC0_COMMAND)            // wait for completion
        {}
    volt = (4.3 * ADC0_RES)/(1023.0 * 64.0);    // calculate voltage
    current = volt/(0.07f * (1.0f + 150000.0f/4750.0f));    // account for voltage divider
    return (current);
}

int main(){
    float avdd, current, set_point;

    setup();

    PORTC_OUT = 0b11011111; // PC5 = 0-> Q6 is on

    for(char i=0; i<10; i++){
        current = 0.98800 * measure_current();
        for(int i=0; i<200; i++)
               disp_float(current);
    }
    set_point = current * 0.8;

    do{

        // measure AVDD
        avdd = .9600 * measure_AVDD();

        for(int i=0; i<200; i++)
            disp_float(avdd);

        // measure current
        current = 0.98800 * measure_current();
        for(int i=0; i<200; i++)
            disp_float(current);

    }while(current > set_point);

    PORTC_OUT = 0b11111111; // PC5 = 0-> Q6 is off

    while(1){
        display_digit('E', 1);
        display_digit('n', 2);
        display_digit('d', 3);
    }

}


