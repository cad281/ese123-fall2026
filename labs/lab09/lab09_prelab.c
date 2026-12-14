
// lab 9 only work on prelab
#define F_CPU 20000000UL
#define del_time 200

#include <util/delay.h>
#include <avr/io.h>
#include "function.h"

#include <stdio.h>
#include <stdlib.h>

static void buzz(){
    int i = 0;

    while(i<1500){
         VPORTF_OUT = 0b01000000;
        _delay_ms(1);

        VPORTF_OUT = 0b00000000;
        _delay_ms(1);
        i++;
    }


}
int main() {

    int hundredths = 0;
    char run = 0;
    int disp_int;

    setup();
    //buzz();

    while(1){

        if(run == 1){
            hundredths--;

            if(hundredths == 0){
            run = 0;
            buzz();
            }
        }



        if((PORTE_IN & 0b00000010) == 0){hundredths = 2000;run = 1;}

        if((PORTE_IN & 0b00000100) == 0){hundredths = 3000;run = 1;}

        if((PORTE_IN & 0b00000001) == 0){hundredths = 1000;run = 1; }

        disp_int = hundredths;

        display_digit (disp_int/1000, 1);
        disp_int = disp_int %1000;

        display_digit('.', 2);
        display_digit (disp_int/100, 2);
        disp_int = disp_int %100;

        display_digit (disp_int/10, 3);
        display_digit (disp_int%10, 4);


    }

}


