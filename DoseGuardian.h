#ifndef DOSEGUARDIAN_H
#define DOSEGUARDIAN_H

#include <LPC214x.h>

void delay_ms(unsigned int ms);

/* LCD: P0.8 to P0.13 */
#define LCD_RS (1U << 8)
#define LCD_EN (1U << 9)
#define LCD_D4 (1U << 10)
#define LCD_D5 (1U << 11)
#define LCD_D6 (1U << 12)
#define LCD_D7 (1U << 13)

#define LCD_DATA_MASK (LCD_D4 | LCD_D5 | LCD_D6 | LCD_D7)

/* Buzzer and acknowledgement button */
#define BUZZER_PIN (1U << 24)
#define ACK_PIN    (1U << 25)

/* Keypad */
#define ROW0 (1U << 16)
#define ROW1 (1U << 17)
#define ROW2 (1U << 18)
#define ROW3 (1U << 19)

#define COL0 (1U << 20)
#define COL1 (1U << 21)
#define COL2 (1U << 22)
#define COL3 (1U << 23)

#endif