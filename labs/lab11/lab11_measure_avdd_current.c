//lab 11

#define F_CPU 20000000UL
#define del_time 1500
#include <avr/io.h>
#include<util/delay.h>

#include "function.h"

#include <xc.h>
float measure_AVDD (void)
{
    float volt;
    float AVDD;
    // set ADC
    ADC0_CTRLC = 0b01000011;		// small cap, Vref reference, prescale 16
    ADC0_MUXPOS = 0b00001101;		// select AIN13 to measure
    ADC0_COMMAND = 0b00000001;		// start conversion
    while (ADC0_COMMAND)            // wait for completion
        {}
    volt = (4.3 * ADC0_RES)/(1023.0 * 64.0);    // calculate voltage
    AVDD = volt*(150000.0+59000.0)/150000.0;    // account for voltage divider
    return (AVDD);
}


float measure_current (void)
{
    float volt;
    float current;
    // set ADC
    ADC0_CTRLC = 0b01000011;		// small cap, Vref reference, prescale 16
    ADC0_MUXPOS = 0b00001101;		// select AIN13 to measure
    ADC0_COMMAND = 0b00000001;		// start conversion
    while (ADC0_COMMAND)            // wait for completion
        {}
    volt = (4.3 * ADC0_RES)/(1023.0 * 64.0);    // calculate voltage
    current = volt/(0.07f * (1.0f + 150000.0f/4750.0f));    // account for voltage divider
    return (current);
}

int main(){
    float avdd, current;

    setup();
    while(1){
        avdd = 1 * measure_current();

        for(int i=0; i<200; i++)
            disp_float(avdd);

    }
