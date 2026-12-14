
// lab 8 no function.h
#define F_CPU 3200000UL
#define dit 200


#include <avr/io.h>

#include <util/delay.h>

void dot(void){
    PORTA_OUT = 0b00000000;
    _delay_ms (dit);
    PORTA_OUT = 0b11111111;
    _delay_ms (dit);

}

void dash(void){
PORTA_OUT = 0b00000000;
    _delay_ms (dit*3);
    PORTA_OUT = 0b11111111;
     _delay_ms (dit);}

int main(void) {
    /* Replace with your application code */

    PORTA_DIR = 0b11111111;
    PORTA_OUT = 0b11111111;
    PORTC_DIR = 0b00100001;
    PORTC_OUT = 0b11111110;
    while (1) {

         dot();
         dot();
         dot();
        _delay_ms (dit*2);

        dash();
        dash();
        dash();
        _delay_ms (dit*2);

        dot();
         dot();
         dot();
        _delay_ms (dit*2);

    }
    return 0;
}



