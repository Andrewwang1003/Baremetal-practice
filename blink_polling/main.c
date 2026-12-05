#include <avr/io.h>

int main(void){
    DDRB |= (1<<DDB5);              // turns led bit to output
    OCR1A = 31249;                  // when counter counts to 31249 triggers a flag turning OCF1A to 1
    TCCR1B |= (1<<WGM12);           // picks CTC mode: when the counter hits OCR1A, reset it to 0
    TCCR1B |= (1<<CS12);            // starts the timer with a sets 256 prescaler
    while(1){
        if(TIFR1 & (1<<OCF1A)){     // if bit 1 of TIFR1 (OCF1A [usually 0]) is set to 1
            PORTB ^= (1<<PORTB5);   // flips the LED 
            TIFR1 = (1<<OCF1A);     // reset the flag to 0 by writing a 1 to OCF1A
        }
    }
   
}