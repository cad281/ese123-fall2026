#define F_CPU 20000000UL
#define del_time 1500

#include <avr/io.h>
#include <util/delay.h>
#include "function.h"
int main(){

    char hr = 0, _12hr = 0;
    char min = 0;
    
    setup();
    
    while(RTC_STATUS) {}
    
        RTC_CLKSEL = 0b00000010;  
        RTC_PER = 59;
        RTC_CTRLA = 0b10100001;// run standly, 16 prescale, enable
        //RTC_CTRLA = 0b11111001;// run standly, 32768 prescale, enable
        
        while(1){
        
            display_digit(_12hr/10, 1);
            display_digit(_12hr%10, 2);
            display_digit(min/10, 3);
            display_digit(min%10, 4);
            PORTA_OUT = (0b00111111 & ~RTC_CNT); // display second and conlon
            PORTC_OUT = 0b11111110; // Q5 on
            _delay_us (del_time);
            PORTC_OUT = 0b11111111; // Q5 off
            
            if(RTC_INTFLAGS & 0b00000001){
                RTC_INTFLAGS = 0b00000001;
                min++;
                if(min == 60){
                    min = 0;
                    _12hr++;
                    if(_12hr>12){
                        _12hr = 1;
                    }
                }
            }
        }
    }
