#include <avr/io.h>
#include <avr/interrupt.h>

int main(void){
    DDRB |= (1<<DDB5);              // turns led bit to output
    OCR1A = 31249;                  // when counter counts to 31249 triggers a flag turning OCF1A to 1
    TIMSK1 |= (1<<OCIE1A);          // Turns on OCIE1A which allows OCF1A to interrupt
    TCCR1B |= (1<<CS12);            // starts the timer after everything before is set up with a sets 256 prescaler
    TCCR1B |= (1<<WGM12);           // picks CTC mode: when the counter hits OCR1A, reset it to 0
    sei();                          // Turns on global interrupts
    while(1){}                      // stops main from returning out
}

ISR(TIMER1_COMPA_vect){        // when OCF1A, Bit I, and OCIE1A are all set to 1, the ISR is automatically called
    PORTB ^= (1<<PORTB5);           // flips the LED 
    
}