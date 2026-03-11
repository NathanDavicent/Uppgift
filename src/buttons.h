#ifndef BUTTONS_H
#define BUTTONS_H

#include <avr/io.h>

#define BTN_PORT PORTB
#define BTN_PIN  PINB
#define BTN_DDR  DDRB

#define BTN1 PB0
#define BTN2 PB1
#define BTN3 PB2
#define BTN4 PB3
#define BTN5 PB4
#define BTN6 PB5

#define BIT_SET(a, b) (a |= (1U << b))
#define BIT_CLEAR(a, b) (a &= ~(1U << b))
#define BIT_FLIP(a, b) (a ^= (1U << b))
#define BIT_CHECK(a, b) (a & (1U << b)) 

#define BUTTON_IS_CLICKED(PIN_REG, BUTTON) (!BIT_CHECK(PIN_REG, BUTTON))

#endif