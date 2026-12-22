#include <avr/io.h>
#include <stdint.h>
#include <stdbool.h>

#define MAXSIZE 5           // A uint16_t can have up to 5 digits, so an array of 5 would be able to carry that
#define CSTRINGSIZE 11
#define VALID 0
#define ERR_FORMAT 1
#define ERR_RANGE 2 
#define ERR_DECIMALOVER 3

//----------------GLOBAL VARIABLES-----------------

uint16_t target_angle = 0;
uint16_t proportional_gain_hundredths = 0;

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

void uart_print_decimal(uint16_t command_value_hundredths){
    char temp[16];
    temp[0] = '\0';    
    uint16_t count = 0;
    uint16_t len = 1;
    while(count < 2){
        for (uint16_t i = len; i > 0; i--) {
            temp[i] = temp[i - 1];
        }
        temp[0] = command_value_hundredths % 10 + '0';
        command_value_hundredths /= 10;
        count++;
        len++;
    }
    for (uint16_t i = len; i > 0; i--) {
            temp[i] = temp[i - 1];
        }
    temp[0] = '.';
    len++;
    do{
        for (uint16_t i = len; i > 0; i--) {
            temp[i] = temp[i - 1];
        }
        temp[0] = command_value_hundredths % 10 + '0' ;
        len++;
        command_value_hundredths /= 10;
    } while(command_value_hundredths > 0);
    uart_send_string(temp);
}

// ---------------- STRING PROCESSING ----------------

uint8_t translate_command(char* string,
                         uint8_t *action,
                         uint32_t *command_value,
                         uint16_t *digits_after_decimal){
    if (string[0] == 'S'){
        *action = 'S';
    } 
    else if (string[0] == 'P'){
        *action = 'P';
    } else {
        return ERR_FORMAT;
    }  
    if(string[1] != ' '){
        return ERR_FORMAT;
    }

    if(*action == 'S'){
        if (string[2] == '\0') {
            return ERR_FORMAT;
        }
        for (uint8_t i = 2; string[i] != '\0'; i++) {
            if(string[i] < '0' || string[i] > '9'){
                return ERR_FORMAT;
            }
            *command_value *= 10;
            *command_value += string[i] - '0';
        }
        if(*command_value > 65535){
            return ERR_RANGE;
        }
        return VALID;
    }

    if(*action == 'P'){
        uint8_t i;
        bool decimal_found = false;
        for (i = 2; string[i] != '\0'; i++) {
            if(i == 2 && (string[i] < '0'|| string[i] > '9' )){
                return ERR_FORMAT;
            }
            if(string[i] >= '0' && string[i] <= '9'){
                *command_value *= 10;
                *command_value += string[i] - '0';
                (*digits_after_decimal)++;
            }
            else if(string[i] == '.'){
                if(decimal_found){
                    return ERR_FORMAT;
                }
                *digits_after_decimal = 0;
                decimal_found = true;
            }
            else{
                return ERR_FORMAT;
            }
        }
        if(*digits_after_decimal == 1){
            *command_value *= 10;
        }
        if((string[i-1] < '0' || string[i-1] > '9' ) || !decimal_found){
            return ERR_FORMAT;
        }
        if(*digits_after_decimal > 2){
            return ERR_DECIMALOVER;
        }
        if(*command_value > 65535){
            return ERR_RANGE;
        }
        return VALID;
    }
    return ERR_FORMAT;
}

// -------------- COMMAND PROCESSING --------------

void uart_print_command(uint8_t action, uint16_t command_value){
    if(action == 'S'){
        uart_send_byte(action);
        uart_send_string(" set to ");
        uart_send_num(command_value);
        uart_send_string("\r\n");
        return;
    }
    uart_send_byte(action);
    uart_send_string(" set to ");
    uart_print_decimal(command_value);
    uart_send_string("\r\n");
}

void uart_print_angle_and_gain(void){
    uart_send_string("S ");
    uart_send_num(target_angle);
    uart_send_string(" P ");
    uart_print_decimal(proportional_gain_hundredths);
    uart_send_string("\r\n");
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

// ---------------- MAIN ----------------

int main(void){
    uart_init();
    led_init();
    uart_send_string("UART READY\r\n");

    uint16_t received_count = 0;
    uint8_t overrun_count = 0;
    bool overran = false;
    bool overlong = false;
    uint8_t notepad[CSTRINGSIZE];
    uint8_t index = 0;
    notepad[0] = '\0';
    bool last_was_cr = false;

    while (1) {
        uint8_t status = uart_receive_status();

        if (status & (1 << DOR0)) {
            overran = true;
            overrun_count++;
        }
        uint8_t received = uart_receive_byte();
        received_count++;

        if (received == '\r' || received == '\n') {
            if(received == '\n' && last_was_cr){
                last_was_cr = false;
                continue;
            }
            last_was_cr = (received == '\r');
            if(overran){
                uart_send_string("ERR line damaged\r\n");
            } 
            else if (overlong){
                uart_send_string("Not enough space, clearing notepad\r\n");
            }
            else if(notepad[0] == '?' && notepad[1] == '\0'){
                uart_print_angle_and_gain();
            } else {
                uint8_t action;
                uint32_t command_value  = 0;
                uint16_t digits_after_decimal = 0;
                uint8_t validity = translate_command((char *)notepad, &action, &command_value, &digits_after_decimal);
                if(validity == VALID){
                    uart_print_command(action, command_value);
                    if(action == 'S'){
                        target_angle = command_value;
                    } else {
                        proportional_gain_hundredths = command_value;
                    }
                } else if (validity == ERR_FORMAT){
                    uart_send_string("ERR bad format\r\n");
                } else if (validity == ERR_RANGE){
                    uart_send_string("ERR out of range\r\n");
                } else if (validity == ERR_DECIMALOVER){
                    uart_send_string("ERR too many decimals\r\n");
                }
            }
            notepad[0] = '\0';
            index = 0;
            overlong = false;
            overran = false;
        }

        else if (index < CSTRINGSIZE - 1 && !overlong) {
            notepad[index] = received;
            index++;
            notepad[index] = '\0';
            last_was_cr = false;
        }

        else {
            last_was_cr = false;
            overlong = true;
        }
    }
}

