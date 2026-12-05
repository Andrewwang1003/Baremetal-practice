#include <avr/io.h>
#include <avr/interrupt.h>

int main(void){
    DDRB |= (1<<DDB5);              // turns led bit to output
    OCR1A = 31249;                  // when counter counts to 31249 triggers a flag turning OCF1A to 1
    TIMSK1 = (1<<OCIE1A);           // Turns on OCIE1A which allows OCF1A to interrupt
    TCCR1A = 0;                     // ensure these bits are set at 0
    TCCR1B = (1<<CS12) | (1<<WGM12);            // picks CTC mode, starts the timer with a sets 256 prescaler
    sei();                          // Turns on global interrupts
    while(1){}                      // stops main from returning out
}

ISR(TIMER1_COMPA_vect){        // when OCF1A, Bit I, and OCIE1A are all set to 1, the ISR is automatically called
    PINB = (1<<PINB5 );           // writing 1 to a PINB bit toggles that PORTB bit which flips the LED
}