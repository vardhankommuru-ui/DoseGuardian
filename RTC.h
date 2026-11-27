#ifndef RTC_H
#define RTC_H

typedef struct
{
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
} RTC_Time;

void RTC_Init(void);
unsigned char RTC_ReadTime(RTC_Time *time);

#endif