
#include <xc.h>

#define _XTAL_FREQ 20000000

// Configuration bits
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

void UART_Init(void)
{
    TRISC6 = 0;  // TX as output
    TRISC7 = 1;  // RX as input

    SPBRG = 129; // 9600 baud at 20 MHz
    BRGH = 1;    // High speed baud rate

    SYNC = 0;    // Asynchronous mode
    SPEN = 1;    // Enable serial port
    TXEN = 1;    // Enable transmission
    CREN = 1;    // Enable reception
}

void UART_Tx(char data)
{
    while(!TXIF);
    TXREG = data;
}

void UART_String(const char *str)
{
    while(*str)
    {
        UART_Tx(*str);
        str++;
    }
}

void main(void)
{
    UART_Init();

    while(1)
    {
        UART_String("HELLO STUDENTS!\r\n");
        __delay_ms(1000);
    }
}
