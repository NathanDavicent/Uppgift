#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"
#include "servo.h"

int main(void) {
    init_servo();
    sei();

    lcd_init();
    lcd_puts("Hallå från AVR!");

    int num = 0;
    while(1) {
        lcd_set_cursor(0,1);
        lcd_printf("Dor oppen %d", num++);
        servo1_set_percentage(100);
        _delay_ms(1000);

        lcd_set_cursor(0,1);
        lcd_printf("Dor stangd %d", num++);
        servo1_set_percentage(-100);
        _delay_ms(1000);
    }
    return 0;
}