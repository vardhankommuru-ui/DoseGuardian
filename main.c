#include "DoseGuardian.h"
#include "LCD.h"
#include "RTC.h"
#include "Keypad.h"

#define ALARM_HOUR   8
#define ALARM_MINUTE 0

void delay_ms(unsigned int ms)
{
    unsigned int i, j;

    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 6000; j++)
        {
            /* Software delay */
        }
    }
}

int main(void)
{
    RTC_Time currentTime;
    char key;
    unsigned char alarmAcknowledged = 0;

    PINSEL0 = PINSEL0;
    PINSEL1 = PINSEL1;

    IO1DIR |= BUZZER_PIN;
    IO1DIR &= ~ACK_PIN;

    IO1CLR = BUZZER_PIN;

    LCD_Init();
    RTC_Init();

    LCD_Clear();
    LCD_String("DoseGuardian");
    LCD_GotoXY(1, 0);
    LCD_String("Medicine Alert");
    delay_ms(2000);

    while(1)
    {
        RTC_ReadTime(&currentTime);

        LCD_Clear();
        LCD_GotoXY(0, 0);
        LCD_String("Time: ");

        LCD_Data('0' + currentTime.hour / 10);
        LCD_Data('0' + currentTime.hour % 10);
        LCD_Data(':');

        LCD_Data('0' + currentTime.minute / 10);
        LCD_Data('0' + currentTime.minute % 10);
        LCD_Data(':');

        LCD_Data('0' + currentTime.second / 10);
        LCD_Data('0' + currentTime.second % 10);

        LCD_GotoXY(1, 0);
        LCD_String("Alarm: 08:00");

        if(currentTime.hour == ALARM_HOUR &&
           currentTime.minute == ALARM_MINUTE)
        {
            if(!alarmAcknowledged)
            {
                LCD_Clear();
                LCD_String("Take Medicine!");
                LCD_GotoXY(1, 0);
                LCD_String("Press ACK");

                IO1SET = BUZZER_PIN;

                while(1)
                {
                    key = Keypad_GetKey();

                    if(!(IO1PIN & ACK_PIN) || key == '#')
                    {
                        IO1CLR = BUZZER_PIN;
                        alarmAcknowledged = 1;

                        LCD_Clear();
                        LCD_String("Medicine Taken");
                        delay_ms(2000);
                        break;
                    }

                    delay_ms(100);
                }
            }
        }
        else
        {
            /* Reset for next day's alarm */
            alarmAcknowledged = 0;
        }

        delay_ms(500);
    }
}