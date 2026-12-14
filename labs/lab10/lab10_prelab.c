// prelab 10

#define F_CPU 20000000UL
#define del_time 200

#include <util/delay.h>
#include <avr/io.h>
#include "function.h"

#include <stdio.h>
#include <stdlib.h>


int main() {

    char hr, _12hr;

    setup();

    _12hr = hr%12;

    if(hr == 0 ){
            _12hr = 0;
        }


    while((PORTE_IN & 0b00000010) != 0){
        for(int i=0; i<60; i++){
            display_digit (_12hr/10, 1);
            display_digit (_12hr%10, 2);

        }


        if((PORTE_IN & 0b00000001) == 0){
            _12hr++;
        if(_12hr > 12) _12hr = 1;
        }
        if((PORTE_IN & 0b00000100) == 0){
            _12hr--;
            if(_12hr == 0){
                _12hr = 12;}
        }
    }
}




