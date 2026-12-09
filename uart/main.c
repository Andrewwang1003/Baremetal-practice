#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#define MAXSIZE 5                   // 0 - 65535 so 5 digits at most
volatile  button_pressed = 0;

void uart_send_byte(uint8_t byte){
    while(!(UCSR0A & (1<<UDRE0))){          // if URD0 has is ocuppied, meaning that it can not transmit a new message wait
    }                                       // then when freed transmit
    UDR0 = byte;                            // transmit this
}

void uart_send_string(const char *string){
    while(*string != '\0'){                 // while not zero byte
        uart_send_byte(*string);          // send the byte of the char
        string++;                           // iterate 1 char fowards
    }
}

void uart_send_num(uint16_t n){
    uint8_t arr[MAXSIZE];                           // creating a stack array
    int8_t top = -1;                                // -1 means empty
    do{
        arr[top + 1] = n % 10;                      // do this while n>0, because we will also allwoing for passing in 0
        top++;                                      // increment by 1 so the stack can add to the next spot
        n/=10;                                      // delete the rightmost digit
    }
    while(n > 0);
    while(top != -1){         
        uart_send_byte(arr[top] + '0');       // if there is more stuff in the stack continue
        top--;                                      // look at the next value in the array
    }   
}

void uart_send_int(int16_t n){
    if (n < 0){                                 // if negative
        uart_send_byte('-');                // send the negative first
        uint16_t pos = 65536 - (uint16_t)n;      // convert the number to a positive by converting it to a uint16 and then subtracting it from the max
        uart_send_num(pos);                     // send the positive number to num
    }
    else{
        uart_send_num(n);
    }
}

void uart_init(void){
    UBRR0H = 0x0;                     // setting baud rate to 9600
    UBRR0L = 0x67;                    // same as above
    UCSR0A = 0;                       // ensuring that UART is running at Asynchronous Normal mode, while resetting other bits 
    UCSR0C = 0x06;                    // ensuring that USART Controls are correct for Asynchronous Normal mode with the bit parity, mode, and stop bits
    UCSR0B = 0x08;                    // turning on the transmitter
}



void timer1_init(void){
    OCR1A = 24999;                  // OCR1A for 10mz
    TIMSK1 |= (1<<OCIE1A);          // when OCF1A flag is triggered the interrupt is executed
    TCCR1A = 0;                     // WGM11:10 = 0 for CTC, no pin output
    TCCR1B = (1<<CS10) | (1<<WGM12) | (1<<CS11);    // CTC mode + 64 prescaler 
}

ISR(TIMER1_COMPA_vect){                     // when I bit, OCF1A and OCIE1A are 1 triggers this
    button_pressed = 1;    
}

int main(void){
    int16_t counter = -50; 
    uart_init();
    uart_send_string("UART ready\r\n");
    timer1_init();
    sei();
    while(1){
        if(button_pressed == 1){
            button_pressed = 0;   
            uart_send_int(counter);
            uart_send_string("\r\n");
            counter++; 
        }
        if(counter>50){
            counter = -50;
        }
    }
}                        

