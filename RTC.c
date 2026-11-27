#include "DoseGuardian.h"
#include "RTC.h"

#define DS1307_ADDR 0xD0

static unsigned char BCD_To_Decimal(unsigned char value)
{
    return ((value >> 4) * 10) + (value & 0x0F);
}

static void I2C0_Start(void)
{
    I2C0CONSET = 0x20;        /* START */
    while(!(I2C0CONSET & 0x08));
    I2C0CONCLR = 0x28;        /* Clear START and SI */
}

static void I2C0_Stop(void)
{
    I2C0CONSET = 0x10;        /* STOP */
    I2C0CONCLR = 0x08;        /* Clear SI */
}

static void I2C0_Write(unsigned char data)
{
    I2C0DAT = data;
    I2C0CONCLR = 0x08;

    while(!(I2C0CONSET & 0x08));
}

static unsigned char I2C0_Read(unsigned char ack)
{
    unsigned char data;

    if(ack)
        I2C0CONSET = 0x04;
    else
        I2C0CONCLR = 0x04;

    I2C0CONCLR = 0x08;

    while(!(I2C0CONSET & 0x08));

    data = I2C0DAT;
    I2C0CONCLR = 0x08;

    return data;
}

void RTC_Init(void)
{
    /* Configure P0.2 SDA0 and P0.3 SCL0 */
    PINSEL0 &= ~(0x0F << 4);
    PINSEL0 |=  (0x05 << 4);

    /* PCLK assumed 15 MHz; approximately 100 kHz I2C */
    I2C0SCLH = 75;
    I2C0SCLL = 75;

    I2C0CONSET = 0x40;        /* I2C enable */
}

unsigned char RTC_ReadTime(RTC_Time *time)
{
    unsigned char sec, min, hour;

    I2C0_Start();

    I2C0_Write(DS1307_ADDR);  /* Write address */
    I2C0_Write(0x00);         /* Start from seconds register */

    I2C0_Start();

    I2C0_Write(DS1307_ADDR | 0x01); /* Read address */

    sec  = I2C0_Read(1);
    min  = I2C0_Read(1);
    hour = I2C0_Read(0);

    I2C0_Stop();

    /* Ignore DS1307 clock-halt bit */
    sec &= 0x7F;

    time->second = BCD_To_Decimal(sec);
    time->minute = BCD_To_Decimal(min);
    time->hour   = BCD_To_Decimal(hour & 0x3F);

    return 1;
}