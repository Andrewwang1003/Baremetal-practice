#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <stdbool.h>
#define MAXSIZE 5                   // 0 - 65535 so 5 digits at most
#define CSTRINGSIZE 11

uint8_t uart_receive_byte(uint16_t *received_count, uint8_t *overrun_count){
    while (!(UCSR0A & (1<<RXC0)));    // while waiting for data to be received
    if(UCSR0A & (1<<DOR0)){
        (*overrun_count)++;
    }
    (*received_count)++;                      // one more byte was received
    return UDR0;                      // when received return the data
}

void uart_send_byte(uint8_t byte){
    while(!(UCSR0A & (1<<UDRE0))){          // if URD0 has is ocuppied, meaning that it can not transmit a new message wait
    }                                       // then when freed transmit
    UDR0 = byte;                            // transmit this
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

void uart_send_string(const char *string){
    while(*string != '\0'){                 // while not zero byte
        uart_send_byte(*string);          // send the byte of the char
        string++;                           // iterate 1 char fowards
    }
}

void uart_process_command(uint8_t *string, uint16_t received_count, uint8_t overrun_count){
    while(*string != '\0'){
         if(*string == 'x'){                   // report
            uart_send_num(received_count);
            uart_send_string(" bytes received\r\n");
            uart_send_num(overrun_count);
            uart_send_string(" overruns counted\r\n");
        } else if(*string == '1'){            // LED on
            PORTB |= (1 << PB5);
            uart_send_byte(*string);
            uart_send_string(" LED on\r\n");
        } else if(*string == '0'){            // LED off
            PORTB &= ~(1 << PB5);
            uart_send_byte(*string);
            uart_send_string(" LED off\r\n");
        } else if(*string == '\r' || *string == '\n'){
            // ignore
        } else {
            uart_send_string("only accepts 1, 0, or x\r\n");
        }
        string++;
    }
}

void uart_init(void){
    UBRR0H = 0x0;                     // setting baud rate to 9600
    UBRR0L = 0x67;                    // same as above
    UCSR0A = 0;                       // ensuring that UART is running at normal speed
    UCSR0C = 0x06;                    // ensuring that USART Controls are correct for Asynchronous Normal mode with the bit parity, mode, and stop bits
    UCSR0B = (1 << RXEN0 ) | (1 << TXEN0);             // turning on the transmitter and receiver
}


void led_init(void){
    DDRB |= (1<<DDB5);      // setting the data direction of Port B bit 5 to 1
}

void uart_ignore_line(void) {
    uint16_t q;
    uint8_t p;
    uint8_t c = uart_receive_byte(&q,&p);
    while(c != '\n' && c != '\r'){
        c = uart_receive_byte(&q,&p);
    }
}


int main(void){
    uart_init();
    uart_send_string("UART READY\r\n");
    led_init();
    uint16_t received_count = 0;
    uint8_t overrun_count = 0;
    uint8_t notepad[CSTRINGSIZE]; 
    uint8_t index = 0;
    notepad[0] = '\0';
    while(1){
        uint8_t received = uart_receive_byte(&received_count, &overrun_count);
        if(index != 10 && (received != '\n' && received != '\r')){
            notepad[index] = received;
            index++;
            notepad[index] = '\0';
        }
        else if(received == '\n' || received == '\r'){
            uart_process_command(notepad, received_count, overrun_count);
            notepad[0] = '\0';
            index = 0;
            received_count = 0;
            overrun_count = 0;
        }
        else{
            uart_send_string("Not enough space, clearing notepad\r\n");
            uart_ignore_line();
            notepad[0] = '\0';
            index = 0;
            received_count = 0;
            overrun_count = 0;

        }
    }
}