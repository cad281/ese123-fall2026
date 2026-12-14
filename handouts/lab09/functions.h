// disable watchdog timer
#pragma config PERIOD = PERIOD_OFF, WINDOW = WINDOW_OFF

// set brown-out detect
#pragma config SLEEP = SLEEP_ENABLED, ACTIVE = ACTIVE_ENABLED
#pragma config SAMPFREQ = SAMPFREQ_1KHZ, LVL = LVL_BODLEVEL7

// set clock to 20MHz
#pragma config FREQSEL = FREQSEL_20MHZ, OSCLOCK = SET

// set SYSCFG0 
#pragma config EESAVE = CLEAR, RSTPINCFG = RSTPINCFG_GPIO
#pragma config CRCSRC = CRCSRC_NOCRC

// set SYSCFG1
#pragma config SUT = SUT_64MS

// unlock memory
#pragma config LB = LB_NOLOCK



// defines
#define USBfet	0b00100000
#define dig1	0b00010000
#define dig2	0b00001000
#define dig3	0b00000100
#define dig4	0b00000010
#define leds	0b00000001
#define tick 400



// includes
#include <avr/io.h>         // declares variables for the ATmega4809 processor
#include <math.h>           // for the log function
#include <stdlib.h>         // random number functions
#include <avr/eeprom.h>     // eeprom 
#include <avr/cpufunc.h>    // eeprom constants


// setup sets up the microcontroller 
void setup (void)
{
	// setup clocks
    CPU_CCP = 0xd8;						// unlock register
    CLKCTRL_XOSC32KCTRLA = 0b00000011;  // enable 32768 Hz external osc
	CPU_CCP = 0xd8;						// unlock register
	CLKCTRL_MCLKCTRLA = 0b00000000;		// 20MHz clock
	CPU_CCP = 0xd8;						// unlock register
	CLKCTRL_MCLKCTRLB = 0b00010000;		// prescaler disabled


	// porta is used for segment drivers
    PORTA_OUT = 0b11111111; // all LEDs off
	PORTA_DIR = 0b11111111;

    
    // portb is unavailable in the 40 pin dip
    PORTB_PIN0CTRL = 0b00000100; // disable input
    PORTB_PIN1CTRL = 0b00000100; // disable input
    PORTB_PIN2CTRL = 0b00000100; // disable input
    PORTB_PIN3CTRL = 0b00000100; // disable input
    PORTB_PIN4CTRL = 0b00000100; // disable input
    PORTB_PIN5CTRL = 0b00000100; // disable input
       
    // portc is used to drive the digit select transistors and the USB switch
    // portc bits 6 and 7 are not connected in the 40 pin dip and are disabled
    PORTC_PIN6CTRL = 0b00000100;    // disable input
    PORTC_PIN7CTRL = 0b00000100;    // disable input
    PORTC_OUT = 0b00111111;         // all off
    PORTC_DIR = 0b11111111;         // unavailable pins output
    
    // portd is unused
    PORTD_DIR = 0b11111111;         // all output
    
    // porte is used for switch inputs and the alarm LED
    PORTE_PIN0CTRL = 0b00001000;	// enable pullup
	PORTE_PIN1CTRL = 0b00001000;	// enable pullup
    PORTE_PIN2CTRL = 0b00001000;	// enable pullup
    PORTE_DIR = 0b00001000;         // PE3 is output for alarm LED
    PORTE_OUT = 0b00000000;         // LED off
    
    // portf is used for the crystal oscillator, analog inputs, and the buzzer
    PORTF_OUT = 0b00000000;         // all off
    PORTF_DIR = 0b01000000;         // enable buzzer output
	PORTF_PIN2CTRL = 0b00000100;    // disable digital input for analog inputs
    PORTF_PIN3CTRL = 0b00000100;    // disable digital input for analog inputs
    PORTF_PIN4CTRL = 0b00000100;    // disable digital input for analog inputs
    PORTF_PIN5CTRL = 0b00000100;    // disable digital input for analog inputs 
	
	// voltage reference setup
	VREF_CTRLA = 0b00110011;		// 4.3 V ADC reference, 4.3V AC reference
	VREF_CTRLB = 0b00000011;		// keep references enabled
	
	// analog to digital converter setup
	ADC0_CTRLA = 0b10000000;		// run standby enabled, ADC disabled
	ADC0_CTRLB = 0b00000110;		// 64 results accumulated
	ADC0_CTRLC = 0b01000011;		// small capacitor, internal reference, prescale 16
	ADC0_CTRLA = 0b10000001;		// ADC enabled
}



// display_digit takes a decimal number (0-9) in the 'number'
// parameter and displays it on a 7-segment LED digit. The
// digit is specified in the 'digit' parameter and must be in
// the range of 1 (leftmost) to 4 (rightmost). The duration
// parameter sets the display time in microseconds.
void display_digit (char number, char digit)
{
	// turn on the appropriate segments
	switch (number)
	{
		case 0:{PORTA_OUT = 0b00000011; break;}
		case 1:{PORTA_OUT = 0b11010111; break;}
		case 2:{PORTA_OUT = 0b01100001; break;}
		case 3:{PORTA_OUT = 0b11000001; break;}
		case 4:{PORTA_OUT = 0b10010101; break;}
		case 5:{PORTA_OUT = 0b10001001; break;}
		case 6:{PORTA_OUT = 0b00001001; break;}
		case 7:{PORTA_OUT = 0b11010011; break;}
		case 8:{PORTA_OUT = 0b00000001; break;}
		case 9:{PORTA_OUT = 0b10010001; break;}
		case 10:{PORTA_OUT = 0b00010001; break;} // for hex output A
		case 11:{PORTA_OUT = 0b00001101; break;} // for hex output b
		case 12:{PORTA_OUT = 0b00101011; break;} // for hex output C
		case 13:{PORTA_OUT = 0b01000101; break;} // for hex output d
		case 14:{PORTA_OUT = 0b00101001; break;} // for hex output E
		case 15:{PORTA_OUT = 0b00111001; break;} // for hex output F
        case ' ':{PORTA_OUT = 0b11111111; break;}
        case '"':{PORTA_OUT = 0b10110111; break;}
        case '\'':{PORTA_OUT = 0b11110111; break;}
		case '-':{PORTA_OUT = 0b11111101; break;}
        case '.':{PORTA_OUT = 0b11111110; break;}
        case '0':{PORTA_OUT = 0b00000011; break;}
		case '1':{PORTA_OUT = 0b11010111; break;}
		case '2':{PORTA_OUT = 0b01100001; break;}
		case '3':{PORTA_OUT = 0b11000001; break;}
		case '4':{PORTA_OUT = 0b10010101; break;}
		case '5':{PORTA_OUT = 0b10001001; break;}
		case '6':{PORTA_OUT = 0b00001001; break;}
		case '7':{PORTA_OUT = 0b11010011; break;}
		case '8':{PORTA_OUT = 0b00000001; break;}
		case '9':{PORTA_OUT = 0b10010001; break;}
        case '=':{PORTA_OUT = 0b11101101; break;}
		case 'A':{PORTA_OUT = 0b00010001; break;}
        case 'C':{PORTA_OUT = 0b00101011; break;}
		case 'E':{PORTA_OUT = 0b00101001; break;}
		case 'F':{PORTA_OUT = 0b00111001; break;}
        case 'G':{PORTA_OUT = 0b00001001; break;}
        case 'H':{PORTA_OUT = 0b00010101; break;}
		case 'I':{PORTA_OUT = 0b11010111; break;}
        case 'J':{PORTA_OUT = 0b11000111; break;}
		case 'L':{PORTA_OUT = 0b00101111; break;}
        case 'N':{PORTA_OUT = 0b00010011; break;}
        case 'O':{PORTA_OUT = 0b00000011; break;}
		case 'P':{PORTA_OUT = 0b00110001; break;}
		case 'S':{PORTA_OUT = 0b10001001; break;}
        case 'U':{PORTA_OUT = 0b00000111; break;}
        case 'Y':{PORTA_OUT = 0b10000101; break;}
        case 'Z':{PORTA_OUT = 0b01100001; break;}
        case '[':{PORTA_OUT = 0b00101011; break;}
        case ']':{PORTA_OUT = 0b11000011; break;}
        case '_':{PORTA_OUT = 0b11101111; break;}
		case 'b':{PORTA_OUT = 0b00001101; break;}
        case 'c':{PORTA_OUT = 0b01101101; break;}
        case 'd':{PORTA_OUT = 0b01000101; break;}
        case 'h':{PORTA_OUT = 0b00011101; break;}
        case 'i':{PORTA_OUT = 0b11011111; break;}
        case 'l':{PORTA_OUT = 0b11010111; break;}
        case 'n':{PORTA_OUT = 0b01011101; break;}
        case 'o':{PORTA_OUT = 0b01001101; break;}
		case 'r':{PORTA_OUT = 0b01111101; break;}
        case 't':{PORTA_OUT = 0b00101101; break;}
        case 'u':{PORTA_OUT = 0b01001111; break;}
		default:PORTA_OUT = 0b11101111;  // underscore for undefined digits
	}
	// turn on the appropriate digit
	switch (digit)
	{
		case 1:
		{
			PORTC_OUTCLR = 0b00010000;
			break;
		}
		case 2:
		{
			PORTC_OUTCLR = 0b00001000;
			break;
		}
		case 3:
		{
			PORTC_OUTCLR = 0b00000100;
			break;
		}
		case 4:
		{
			PORTC_OUTCLR = 0b00000010;
			break;
		}
	}
    _delay_us (del_time);           // wait to see light   
    PORTC_OUTSET = 0b00011111;      // all digits off
}



// measure AVDD voltage 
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



// This is a function to display floating point
// numbers in the range of 0.001 to 9999
void disp_float (float number)
{
    int temp; 
    if (number > 9999.5) // out of range 
    {
        display_digit ('-', 1);
        display_digit ('-', 2);
        display_digit ('-', 3);
        display_digit ('-', 4);
        return;
    }
    else if (number < 0) // out of range
    {
        display_digit ('-', 1);
        return;
    }
    else if (number >= 1000)
    {
        temp = number;   // coerce to integer
    }
    else if (number >= 100)
    {
        temp = 10 * number;
        display_digit ('.', 3);
    }
    else if (number >= 10)
    {
        temp = 100 * number; 
        display_digit ('.', 2);
    }
    else 
    {
        temp = 1000 * number; 
        display_digit ('.', 1);
    }
    display_digit (temp/1000, 1);
    temp = temp % 1000; 
    display_digit (temp/100, 2); 
    temp = temp % 100; 
    display_digit (temp/10, 3);
    display_digit (temp%10, 4);   
}



// display_hex displays numbers from 0 to FFFF inclusive on the 7 segment display
void display_hex (unsigned int number)
{
	char dig;
	dig = number / 0x1000;				// integer division: get first digit
	display_digit(dig, 1);              // display 16^4 digit
	number %= 0x1000;					// compute remainder
	dig = number / 0x100;				// get second digit
	display_digit(dig, 2);              // display 16^3 digit
	number %= 0x100;					// compute remainder
	dig = number / 0x10;				// gets third digit
	display_digit(dig, 3);              // display 16 digit
	number %= 0x10;						// compute remainder
	display_digit(number, 4);           // display ones digit
}