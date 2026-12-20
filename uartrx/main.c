#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <stdbool.h>

uint8_t uart_receive_byte(){
    while (!(UCSR0A & (1<<RXC0)));    // while waiting for data to be recieved
    return UDR0;                      // when recieved return the data
}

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

void uart_init(void){
    UBRR0H = 0x0;                     // setting baud rate to 9600
    UBRR0L = 0x67;                    // same as above
    UCSR0A = 0;                       // ensuring that UART is running at normal speed
    UCSR0C = 0x06;                    // ensuring that USART Controls are correct for Asynchronous Normal mode with the bit parity, mode, and stop bits
    UCSR0B = (1 << RXEN0 ) | (1 << TXEN0);             // turning on the transmitter and reciever
}


void led_init(void){
    DDRB |= (1<<DDB5);      // setting the data direction of Port B bit 5 to 1
}


int main(void){
    uart_init();
    led_init();
    uart_send_string("UART READY\r\n");
    while(1){
        uint8_t received = uart_recieve_byte();                     // currrently runs when I type it make it so that it sends the most recnet one
        if(received != '1' && received != '0' && received != '\r' && received != '\n'){     // if not recieved 1, 0 or new line print out this error
            uart_send_string("only accepts 1 and 0\r\n");
        }
        if(received == '1'){                                        // recieved 1
            PORTB |= (1 << PB5);                                    // turn on LED
            uart_send_byte(received);                         // return we 1
            uart_send_string(" LED on\r\n");                // tell user                                           
        } else if(received == '0'){                                 // recieved 0
            PORTB &= ~(1 << PB5);                                   // Turn OFF LED
            uart_send_byte(received);                         // tell user we recieved
            uart_send_string(" LED off\r\n");               // tell user we recieved 
        }
    }
}
