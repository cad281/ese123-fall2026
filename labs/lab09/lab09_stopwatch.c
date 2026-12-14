//lab 9 stopwatch

#define F_CPU 20000000UL
#define del_time 1500

#include <stdio.h>
#include <stdlib.h>
#include <util/delay.h>
#include <avr/io.h>
#include "function.h"
/*
 *
 */
int main() {

    int number = 0;
    char run = 0;
    int disp_int;

    setup();

    while(RTC_STATUS){}

    RTC_CLKSEL = 0b00000010;
    RTC_PER = 327;
    RTC_CTRLA = 0b10000001;

    while(1){

        if(run == 1)  number++;

        if(number == 0)run = 0;

        if((PORTE_IN & 0b00000001) == 0){run = 1;
        }

        if(number == 9999){
            number = 0;}


        if((PORTE_IN & 0b00000100) == 0){number = 0;}

        if((PORTE_IN & 0b00000010) == 0){run = 0; }

        disp_int = number;

        display_digit (disp_int/1000, 1);
        disp_int = disp_int %1000;

        display_digit('.', 2);
        display_digit (disp_int/100, 2);
        disp_int = disp_int %100;

        display_digit (disp_int/10, 3);
        display_digit (disp_int%10, 4);

        while((RTC_INTFLAGS & 0b000000001) == 0){}
        RTC_INTFLAGS = 0b00000001;


    }

}
