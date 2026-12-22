#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

bool translate_command(uint8_t *string,
                         uint8_t *action,
                         uint16_t *whole_value,
                         uint16_t *decimal_place) {
    if (string[0] == 'S') {
        *action = 'S';
    } else if (string[0] == 'P') {
        *action = 'P';
    } else {
        return false;
    }

    if (string[1] != ' ') {
        return false;
    }

    if (*action == 'S') {
        if (string[2] == '\0') {
            return false;
        }
        for (uint8_t i = 2; string[i] != '\0'; i++) {
            if (string[i] < '0' || string[i] > '9') {
                return false;
            }
            *whole_value *= 10;
            *whole_value += string[i] - '0';
        }
        return true;
    }

    if (*action == 'P') {
        bool decimal_found = false;
        uint8_t i;
        for (i = 2; string[i] != '\0'; i++) {
            if (i == 2 && (string[i] < '0' || string[i] > '9')) {
                return false;
            }
            if (string[i] >= '0' && string[i] <= '9') {
                *whole_value *= 10;
                *whole_value += string[i] - '0';
                (*decimal_place)++;
            } else if (string[i] == '.') {
                if (decimal_found) {
                    return false;
                }
                *decimal_place = 0;
                decimal_found = true;
            } else {
                return false;
            }
        }
        if ((string[i - 1] < '0' || string[i - 1] > '9') || !decimal_found) {
            return false;
        }
        return true;
    }

    return false;
}

void uart_print_command(uint8_t action, uint16_t whole_value, uint16_t decimal_place){
    if(action == 'S'){
        uart_send_byte(action);
        uart_send_string(" set to ");
        uart_send_num(whole_value);
        uart_send_string("\r\n");
        return;
    }
    char temp[16];
    temp[0] = '\0';    
    uint16_t count = 0;
    uint16_t len = 1;
    while(count < decimal_place){
        for (uint16_t i = len; i > 0; i--) {
            temp[i] = temp[i - 1];
        }
        temp[0] = whole_value % 10 + '0';
        whole_value /= 10;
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
        temp[0] = whole_value % 10 + '0' ;
        whole_value /= 10;
        len++;
    } while(whole_value > 0);
    uart_send_byte(action);
    uart_send_string(" set to ");
    uart_send_string(temp);
    uart_send_string("\r\n");
}

int main(void) {
    uint8_t action = 0;
    uint16_t whole_value = 0;
    uint16_t decimal_place = 0;
    char notepad[] = "S 22";

    bool validity = translate_command((uint8_t *)notepad, &action, &whole_value, &decimal_place);
    uart_print_command(action, whole_value, decimal_place);

    return 0;
}
