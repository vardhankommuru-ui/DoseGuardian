#include "DoseGuardian.h"
#include "Keypad.h"

static const char keymap[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

static const unsigned int rows[4] =
{
    ROW0, ROW1, ROW2, ROW3
};

static const unsigned int cols[4] =
{
    COL0, COL1, COL2, COL3
};

void Keypad_Init(void)
{
    /* Rows are outputs; columns are inputs */
    IO1DIR |= ROW0 | ROW1 | ROW2 | ROW3;
    IO1DIR &= ~(COL0 | COL1 | COL2 | COL3);

    IO1SET = ROW0 | ROW1 | ROW2 | ROW3;
}

char Keypad_GetKey(void)
{
    unsigned int r, c;

    for(r = 0; r < 4; r++)
    {
        IO1SET = ROW0 | ROW1 | ROW2 | ROW3;
        IO1CLR = rows[r];

        delay_ms(2);

        for(c = 0; c < 4; c++)
        {
            if(!(IO1PIN & cols[c]))
            {
                delay_ms(20);  /* debounce */

                if(!(IO1PIN & cols[c]))
                {
                    while(!(IO1PIN & cols[c]));

                    return keymap[r][c];
                }
            }
        }
    }

    return 0;
}