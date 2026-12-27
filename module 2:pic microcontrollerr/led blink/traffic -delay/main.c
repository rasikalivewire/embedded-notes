/*
 * File:   blink.c
 * Author: Livewire
 *
 * Created on 27 June, 2026, 10:10 AM
 */


#include <xc.h>

// Configuration Bits
#pragma config FOSC = HS     // High Speed Oscillator (e.g., 20MHz crystal)
#pragma config WDTE = OFF    // Watchdog Timer Disabled
#pragma config PWRTE = OFF   // Power-up Timer Disabled
#pragma config BOREN = OFF   // Brown-out Reset Disabled
#pragma config LVP = OFF     // Low-Voltage Programming Disabled
#pragma config CPD = OFF     // Data EEPROM Code Protection Disabled
#pragma config WRT = OFF     // Flash Program Memory Write Enable
#pragma config CP = OFF      // Code Protection Disabled

#define _XTAL_FREQ 20000000  // Set clock frequency to 20MHz

void main() {
    TRISB = 0; // Configure PORTB as output
    
    while(1) {
        // --- STATE 1: N/S Green, E/W Red ---
        RB0 = 1; // Binary: 0000 0100 (RB2 High for N/S Green)
        RB1 = 0; // Binary: 0000 0001 (RD0 High for E/W Red)
        RB2 = 0;
       
        RB3 = 1;
        RB4 = 0;
        RB5 = 0;
         __delay_ms(5000); // 5 seconds delay
        
        // --- STATE 2: N/S Yellow, E/W Red ---
        RB0 = 0; // Binary: 0000 0010 (RB1 High for N/S Yellow)
        RB1 = 1; // Binary: 0000 0001 (RD0 High for E/W Red)
        RB2 = 0;
        
        RB3 = 0;
        RB4 = 1;
        RB5 = 0;
        __delay_ms(2000); // 2 seconds delay
        
        // --- STATE 3: N/S Red, E/W Green ---
        RB0 = 0; // Binary: 0000 0001 (RB0 High for N/S Red)
        RB1 = 0; // Binary: 0000 0100 (RD2 High for E/W Green)
        RB2 = 1;
        
        RB3 = 0;
        RB4 = 0;
        RB5 = 1;
        __delay_ms(5000); // 5 seconds delay
        
        RB0 = 0; // Binary: 0000 0010 (RB1 High for N/S Yellow)
        RB1 = 1; // Binary: 0000 0001 (RD0 High for E/W Red)
        RB2 = 0;
        
        RB3 = 0;
        RB4 = 1;
        RB5 = 0;
        __delay_ms(2000); // 2 seconds delay
    }
}

