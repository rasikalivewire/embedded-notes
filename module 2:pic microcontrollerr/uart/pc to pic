
#include <xc.h>

#define _XTAL_FREQ 20000000

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

void UART_Init()
{
    TRISC6 = 0;
    TRISC7 = 1;

    SPBRG = 129;
    BRGH = 1;

    SYNC = 0;
    SPEN = 1;
    TXEN = 1;
    CREN = 1;
}

void UART_Tx(char data)
{
    while(!TXIF);
    TXREG = data;
}

char UART_Rx()
{
    while(!RCIF);

    if(OERR)
    {
        CREN = 0;
        CREN = 1;
    }

    return RCREG;
}

void main()
{
    char received;

    UART_Init();

    while(1)
    {
        received = UART_Rx();

        UART_Tx(received);
    }
}
