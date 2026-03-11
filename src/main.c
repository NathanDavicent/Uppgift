
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include "buttons.h"
#include "millis.h"
#include "servo.h"
#include "uart.h"
#include "lcd.h"

// Configure a button pin as input with internal pull-up
void init_button(uint8_t pin) {
        BTN_DDR &= ~(1 << pin);  // input
        BTN_PORT |= (1 << pin);  // enable pull-up
    }

int main(void) {

    // System states
    typedef enum {
        STATE_IDLE,
        STATE_OPEN,
        STATE_WRONG
    } DoorState;

    int password = 12345;                  // correct password
    int entered_password = 0;              // user entered password
    DoorState current_state = STATE_IDLE;

    int cursor_pos = 0;                    // position for digits on LCD

    // Initialize hardware
    uart_init();
    millis_init();
    init_servo();
    lcd_init();
    sei();                                 // enable interrupts

    // Initialize buttons
    init_button(BTN1);
    init_button(BTN2);
    init_button(BTN3);
    init_button(BTN4);
    init_button(BTN5);
    init_button(BTN6);

    while(1) {
        
        // Button 1 → digit 1
        if (!(BTN_PIN & (1 << BTN1))) {
            if (cursor_pos < 5) {                              // limit to 5 digits
                entered_password = entered_password * 10 + 1;  // build number

                lcd_set_cursor(cursor_pos, 1);
                lcd_puts("1");

                cursor_pos++;
                _delay_ms(200);                                // debounce delay
            }
        }

        // Button 2 → digit 2
        if (!(BTN_PIN & (1 << BTN2))) {
            if (cursor_pos < 5) {
                entered_password = entered_password * 10 + 2;

                lcd_set_cursor(cursor_pos, 1);
                lcd_puts("2");

                cursor_pos++;
                _delay_ms(200);
            }
        }

        // Button 3 → digit 3
        if (!(BTN_PIN & (1 << BTN3))) {
            if (cursor_pos < 5) {
                entered_password = entered_password * 10 + 3;

                lcd_set_cursor(cursor_pos, 1);
                lcd_puts("3");

                cursor_pos++;
                _delay_ms(200);
            }
        }

        // Button 4 → digit 4
        if (!(BTN_PIN & (1 << BTN4))) {
            if (cursor_pos < 5) {
                entered_password = entered_password * 10 + 4;

                lcd_set_cursor(cursor_pos, 1);
                lcd_puts("4");

                cursor_pos++;
                _delay_ms(200);
            }
        }

        // Button 5 → digit 5
        if (!(BTN_PIN & (1 << BTN5))) {
            if (cursor_pos < 5) {
                entered_password = entered_password * 10 + 5;

                lcd_set_cursor(cursor_pos, 1);
                lcd_puts("5");

                cursor_pos++;
                _delay_ms(200);
            }
        }

        // Button 6 → confirm password
        if (!(BTN_PIN & (1 << BTN6))) {
            if (cursor_pos == 5) {                     // only check after 5 digits
                if (entered_password == password) {
                current_state = STATE_OPEN;            // correct password
                } else {
                current_state = STATE_WRONG;           // wrong password
                }
            }
            _delay_ms(200);
        }

        // State machine controlling system behavior
        switch(current_state) {
        case STATE_IDLE:
            if (cursor_pos == 0){                    // show prompt once
                lcd_set_cursor(0,0);
                lcd_puts("Enter password");
                servo1_set_percentage(0);            // door closed
            }
            break;

        case STATE_OPEN:
            lcd_clear();
            lcd_set_cursor(0,0);
            lcd_puts("Door opened");
            servo1_set_percentage(100);
            _delay_ms(5000);
            entered_password = 0;                  // reset for next attempt
            cursor_pos = 0;
            lcd_clear();
            current_state = STATE_IDLE;
            break;

        case STATE_WRONG:
            lcd_clear();
            lcd_set_cursor(0,0);
            lcd_puts("Wrong password");
            _delay_ms(5000);
            entered_password = 0;                  // reset for next attempt
            cursor_pos = 0;
            lcd_clear();
            current_state = STATE_IDLE;
            break;
        }
    }

    return 0;
}