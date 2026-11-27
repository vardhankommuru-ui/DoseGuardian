#include "DoseGuardian.h"
#include "LCD.h"

static void LCD_EnablePulse(void)
{
    IO0SET = LCD_EN;
    delay_ms(1);
    IO0CLR = LCD_EN;
    delay_ms(1);
}

static void LCD_SendNibble(unsigned char nibble)
{
    IO0CLR = LCD_DATA_MASK;

    if(nibble & 0x01) IO0SET = LCD_D4;
    if(nibble & 0x02) IO0SET = LCD_D5;
    if(nibble & 0x04) IO0SET = LCD_D6;
    if(nibble & 0x08) IO0SET = LCD_D7;

    LCD_EnablePulse();
}

static void LCD_SendByte(unsigned char value)
{
    LCD_SendNibble(value >> 4);
    LCD_SendNibble(value & 0x0F);
}

void LCD_Command(unsigned char cmd)
{
    IO0CLR = LCD_RS;
    LCD_SendByte(cmd);
    delay_ms(2);
}

void LCD_Data(unsigned char data)
{
    IO0SET = LCD_RS;
    LCD_SendByte(data);
    delay_ms(2);
}

void LCD_Init(void)
{
    PINSEL0 &= ~(0x3FU << 16);

    IO0DIR |= LCD_RS | LCD_EN | LCD_DATA_MASK;

    delay_ms(20);

    IO0CLR = LCD_RS | LCD_EN;

    LCD_SendNibble(0x03);
    delay_ms(5);

    LCD_SendNibble(0x03);
    delay_ms(1);

    LCD_SendNibble(0x03);
    LCD_SendNibble(0x02);

    LCD_Command(0x28);  /* 4-bit, 2-line */
    LCD_Command(0x0C);  /* Display ON */
    LCD_Command(0x06);  /* Auto increment */
    LCD_Command(0x01);  /* Clear display */
    delay_ms(2);
}

void LCD_String(const char *str)
{
    while(*str)
    {
        LCD_Data(*str++);
    }
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
    delay_ms(2);
}

void LCD_GotoXY(unsigned char row, unsigned char col)
{
    if(row == 0)
        LCD_Command(0x80 + col);
    else
        LCD_Command(0xC0 + col);
}