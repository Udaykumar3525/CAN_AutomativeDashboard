#include <xc.h>
#include "functions1.h"

/*
Name        : UdayKumar Upputuri
Date        : 17-05-2026.
Project     : CAN BASED AUTOMOTIVE DASHBOARD (ECU1).
Description : This project implements ECU1 functionality in an automotive
              embedded system using CAN communication. The system reads
              vehicle speed from the ADC module and gear position from
              digital switches, then transmits the processed data over
              the CAN bus to other ECU3 for dashboard monitoring and
              display purposes.

-------------------- ECU1 WORK FLOW --------------------
Step 1 : Initialize ADC module (Used to read analog speed sensor values)
         Initialize CAN module (Used for transmitting vehicle data to other ECUs)
         Initialize Digital Keypad (Used to detect gear up and gear down switches)
Step 2 : Read vehicle speed  (ADC reads analog voltage from potentiometer/sensor and converts it into digital value)
Step 3 : Convert ADC value into speed (ADC range 0-1023 is scaled into vehicle speed range 0-160 km/h)
Step 4 : Read gear position (Digital keypad detects switch press for gear up and gear down operations)
Step 5 : Process gear value (Gear values are converted into characters like 'N', '1', '2', '3', '4', '5', 'R')
Step 6 : Convert speed value into string  (Integer speed value is converted into character  array for CAN transmission)
Step 7 : Transmit speed data through CAN (Speed message with SPEED_MSG_ID is transmitted to CAN bus)
         Transmit gear data through CAN  (Gear message with GEAR_MSG_ID is transmitted to CAN bus)
Step 8 : Repeat continuously  (Real-time vehicle monitoring and communication)

*/


/*
void init_config(void)
{
	init_uart();

	puts("ECU1 Data. Press any key to continue\n\r");
	getch();    
}
*/

void main(void)
{
    unsigned int adc_val;
    uint16_t speed;
    uint8_t gear;
    char speed_str[5];     // to store speed as string
    char gear_str[3];      //to store gear as string to print in clcd
    

    // Initializations
    init_adc();
    init_can();
    init_digital_keypad();
    
    /* To chcek the result in CLCD or UART using loopback mode before sending to CAN */
    //init_clcd();
    //init_config();
    //init_matrix_keypad();
    
    __delay_ms(100);   
    
    while (1)
    {
        // Get values from functions
        speed = get_speed();
        gear  = get_gear_pos();
        
        //Manual conversion of speed (int -> string)
        speed_str[0] = (speed / 100) + '0';
        speed_str[1] = ((speed / 10) % 10) + '0';
        speed_str[2] = (speed % 10) + '0';
        speed_str[3] = '\0';
        
        // Boundary conditions
        if (gear > 5){
            gear = 6;
            gear_str[0] = 'R';   // Reverse
        }
        else if (gear < 1)
            gear_str[0] = 'N';   // Neutral
        else
            gear_str[0] = gear + '0';
        
        gear_str[1] = '\0';

        
        can_transmit(SPEED_MSG_ID, speed_str, 3);
        __delay_ms(50);
        can_transmit(GEAR_MSG_ID, gear_str, 1);
        __delay_ms(50);
        
        
         /*
        // Print on CLCD
        clcd_print("SPD:", 0x80);           // First line
        clcd_print(speed_str, 0x84);

        clcd_print("GEAR:", 0xC0);          // Second line
        char gear_str[2] = {gear, '\0'};
        clcd_print(gear_str, 0xC6);

        __delay_ms(200);   // small delay for stability
        */
    }
}


/*
   CAN vs Matrix Keypad 
   CAN uses: RB2 -> CAN RX,  RB3 -> CAN TX, 
   Do NOT modify TRISB for these pins while using CAN, Using Matrix Keypad on RB2/RB3 will disturb CAN transmission

   UART vs Digital Keypad 
   UART uses: RC6 ? TX, RC7 ? RX
   Do NOT modify TRISC for these pins while using UART,Using Digital Keypad on RC6/RC7 will break UART communication

   Important Note 
   Pins are multiplexed ? one pin supports multiple functions
   Changing TRIS affects pin functionality, Always use only free pins for keypad to avoid conflicts
   
   CAN - LOOP BACk MODE - printing using UART - so using digital keypad 
   if u printing in clcd without uart then use MKP , no CAN used
    
 when u using - DKP - remebmber , comment MKP related things and change function calls in main and in.c (get_speed, get_gear)
 likewise for using mkp also same 
*/
