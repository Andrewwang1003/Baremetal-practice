
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <stdbool.h>

#define MAXSIZE 5
#define CSTRINGSIZE 11

// ---------------- UART FUNCTIONS ----------------

uint8_t uart_receive_byte(void) {
    while (!(UCSR0A & (1 << RXC0)));
    return UDR0;
}

uint8_t uart_receive_status(void) {
    while (!(UCSR0A & (1 << RXC0)));
    return UCSR0A;
}

void uart_send_byte(uint8_t byte) {
    while (!(UCSR0A & (1 << UDRE0)));

    UDR0 = byte;
}

void uart_send_num(uint16_t n) {
    uint8_t arr[MAXSIZE];
    int8_t top = -1;

    do {
        arr[top + 1] = n % 10;
        top++;
        n /= 10;
    } while (n > 0);

    while (top != -1) {
        uart_send_byte(arr[top] + '0');
        top--;
    }
}

void uart_send_string(const char *string) {
    while (*string != '\0') {
        uart_send_byte(*string);
        string++;
    }
}

// ---------------- STRING PROCESSING ----------------

bool uart_process_string(uint8_t *string
                        uint8_t *action,
                        uint16_t *whole_value,
                        uint16_t *decimal_place,){
    if (string[0] == 'S'){
        *action = 'S';
    } 
    else if (string[0] == 'P'){
        *action = 'P'
    } else {
        return false;
    }  
    if(string[1] != ' '){
        return false;
    }

    if(*action == 'S'){
        for (uint8_t i = 2; string[i] != '\0'; i++) {
            *whole_value *= 10;
            if(string[i] < 48 || string[i] > 57){
                return false
            }
            whole_value = *string + '0'
        }
        return true;
    }

    if(*action == 'P'){
        for (uint8_t i = 2; string[i] != '\0'; i++) {
            if(*string >= 48 && *string <= 58){
                *whole_value *= 10;
                whole_value = *string + '0';
                (*decimal_place)++;
            }
        }
        return true;



        while(*string != '\0'){
            if(*string >= 48 && *string <= 58){
                *whole_value *= 10;
                *whole_value = *string + '0'
                (*decimal_place)++;
            }
            else if(*string == '.'){
                *decimal_place = 0;
            }
            else {
                return false;
            }
            string++;
        }
        return true;
    }
}

// ---------------- INITIALIZATION ----------------

void uart_init(void) {
    UBRR0H = 0x00;
    UBRR0L = 0x67;

    UCSR0A = 0x00;
    UCSR0C = 0x06;

    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
}

void led_init(void) {
    DDRB |= (1 << DDB5);
}

// ---------------- INPUT HANDLING ----------------

uint8_t uart_ignore_line(void) {
    uint8_t c = uart_receive_byte();
    while (c != '\n' && c != '\r') {
        c = uart_receive_byte();
    }
    return c;
}

// ---------------- MAIN ----------------

int main(void){
    uart_init();
    led_init();
    uart_send_string("UART READY\r\n");

    uint16_t received_count = 0;
    uint8_t overrun_count = 0;
    uint8_t char_count = 0;
    uint8_t notepad[CSTRINGSIZE];
    uint8_t index = 0;
    notepad[0] = '\0';
    bool last_value = false;

    while (1) {
        uint8_t status = uart_receive_status();

        if (status & (1 << DOR0)) {
            overrun_count++;
        }
        uint8_t received = uart_receive_byte();
        received_count++;

        if (received == '\r' || received == '\n') {
            if(received == '\n' && last_value){
                last_value = false;
                continue;
            }
            last_value = (received == '\r');
            uint8_t action;
            uint16_t whole_value = 0;
            uint16_t decimal_place = 0;

            bool validity = uart_process_string((char *)notepad, &action, &whole_value, &decimal_place);

            notepad[x] = '\0';
            index = 0;
            char_count = 0;
        }

        else if (index < CSTRINGSIZE - 1) {
            notepad[index] = received;
            index++;
            notepad[index] = '\0';
            char_count++;
            last_value = false;
        }

        else {
            uart_send_string("Not enough space, clearing notepad\r\n");
            uint8_t ending = uart_ignore_line();
            last_value = (ending == '\r');
            notepad[0] = '\0';
            index = 0;
            char_count = 0;
        }
    }
}

