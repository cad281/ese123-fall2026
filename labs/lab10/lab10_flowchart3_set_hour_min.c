#define F_CPU 20000000UL
#define del_time 200

#define UP_BIN 0b00000001 //PE0
#define OK_BIN 0b00000010 //PE1
#define DOWN_BIN 0b00000100 //PE2

#include <stdio.h>
#include <stdlib.h>
#include <util/delay.h>
#include <avr/io.h>
#include "function.h"


char up_pressed(){return ((PORTE_IN & UP_BIN) == 0);}
char ok_pressed(){return ((PORTE_IN & OK_BIN) == 0);}
char down_pressed(){return ((PORTE_IN & DOWN_BIN) == 0);}

//void rtc_setip(){
    

//}

int main() {
    
    char _12hr = 1, min, sec = 0, count = 0;
    
    setup();
    
    //set up RTC
    while(RTC_STATUS) {}
    
        RTC_CLKSEL = 0b00000010;  
        RTC_PER = 59;
        RTC_CTRLA = 0b10100001;// run standly, 16 prescale, enable
        //RTC_CTRLA = 0b11111001;// run standly, 32768 prescale, enable
        
    while(!ok_pressed()){ 
        for(int i=0; i<60; i++){
            display_digit (_12hr/10, 1);
            display_digit (_12hr%10, 2);
    
        }

        
        if((up_pressed)()){
            _12hr++;
        if(_12hr > 12) _12hr = 1;
            _delay_ms(500);
        }
        
        if((down_pressed)()){
            _12hr--;
        
            if(_12hr == 0){
                _12hr = 12;
            }
            _delay_ms(500);
        }
    }
    //if(ok_pressed()){
        while(ok_pressed())
        {
            display_digit(_12hr/10, 1);
            display_digit(_12hr%10, 2);
        }
        
        while(!ok_pressed()){ 
        for(int i=0; i<30; i++){
            display_digit (_12hr/10, 1);
            display_digit (_12hr%10, 2);
            display_digit (min/10, 3);
            display_digit (min%10, 4);
    
        }

        
        if((up_pressed)()){
            min++;
        if(min > 59) min = 0;
            _delay_ms(500);
        }
        
        if((down_pressed)()){
          
            if(min == 0){
                min = 60;
            }
            min--;
           
            _delay_ms(500);
        }
    }
        
        RTC_CNT = 0;
        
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
                    _12hr = (_12hr == 12) ? 1:_12hr+1;
                }
            }
        
        }
    //}
   }
