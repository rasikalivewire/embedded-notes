
#include <xc.h>
#include <stdio.h>

#define _XTAL_FREQ 20000000

// Configuration bits
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

// Stopwatch variables
volatile unsigned char ticks = 0;
volatile unsigned char seconds = 0;
volatile unsigned char minutes = 0;
volatile unsigned char running = 0;

// UART Initialization
void UART_Init(void)
{
    TRISC6 = 0;       // TX output
    TRISC7 = 1;       // RX input

    SPBRG = 129;      // 9600 baud at 20 MHz
    BRGH = 1;
    SYNC = 0;

    SPEN = 1;
    TXEN = 1;
    CREN = 1;
}

// Send one character
void UART_Write(char data)
{
    while(!TXIF);
    TXREG = data;
}

// Send string
void UART_String(const char *str)
{
    while(*str)
    {
        UART_Write(*str++);
    }
}

// Display stopwatch on same terminal line
void Display_Time(void)
{
    unsigned char m, s, state;
    char buffer[40];

    // Safely read ISR variables
    GIE = 0;

    m = minutes;
    s = seconds;
    state = running;

    GIE = 1;

    sprintf(buffer,
            "\rTIME: %02u:%02u  %s   ",
            (unsigned int)m,
            (unsigned int)s,
            state ? "RUNNING" : "STOPPED");

    UART_String(buffer);
}

// Timer1 Initialization
void Timer1_Init(void)
{
    T1CON = 0x30;     // Prescaler 1:8, Timer OFF

    TMR1H = 0x85;
    TMR1L = 0xEE;

    TMR1IF = 0;
    TMR1IE = 1;

    PEIE = 1;
    GIE = 1;

    TMR1ON = 1;
}

// Timer1 Interrupt Service Routine
void __interrupt() ISR(void)
{
    if(TMR1IF)
    {
        TMR1ON = 0;

        // Reload Timer1
        TMR1H = 0x85;
        TMR1L = 0xEE;

        TMR1IF = 0;

        TMR1ON = 1;

        if(running == 1)
        {
            ticks++;

            if(ticks >= 20)
            {
                ticks = 0;

                seconds++;

                if(seconds >= 60)
                {
                    seconds = 0;
                    minutes++;

                    if(minutes >= 100)
                    {
                        minutes = 0;
                    }
                }
            }
        }
    }
}

// Main Function
void main(void)
{
    unsigned char old_seconds = 255;
    unsigned char old_minutes = 255;
    unsigned char old_running = 255;

    // Configure push-button pins
    TRISB = 0x07;

    // Enable PORTB internal pull-ups
    OPTION_REGbits.nRBPU = 0;

    // Initialize UART
    UART_Init();

    // Initialize Timer1
    Timer1_Init();

    __delay_ms(100);

    UART_String("\r\nDIGITAL STOPWATCH\r\n");

    while(1)
    {
        // START button - RB0
        if(RB0 == 0)
        {
            __delay_ms(30);

            if(RB0 == 0)
            {
                running = 1;

                while(RB0 == 0);
                __delay_ms(30);
            }
        }

        // STOP button - RB1
        if(RB1 == 0)
        {
            __delay_ms(30);

            if(RB1 == 0)
            {
                running = 0;

                while(RB1 == 0);
                __delay_ms(30);
            }
        }

        // RESET button - RB2
        if(RB2 == 0)
        {
            __delay_ms(30);

            if(RB2 == 0)
            {
                GIE = 0;

                running = 0;
                ticks = 0;
                seconds = 0;
                minutes = 0;

                GIE = 1;

                while(RB2 == 0);
                __delay_ms(30);
            }
        }

        // Read current stopwatch values
        unsigned char m, s, state;

        GIE = 0;

        m = minutes;
        s = seconds;
        state = running;

        GIE = 1;

        // Update same terminal line
        if(m != old_minutes ||
           s != old_seconds ||
           state != old_running)
        {
            Display_Time();

            old_minutes = m;
            old_seconds = s;
            old_running = state;
        }
    }
}
