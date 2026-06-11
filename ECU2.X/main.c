#include <xc.h>
#include "functions2.h"

/*
Name        : UdayKumar Upputuri.
Date        : 17-05-2026.
Project     : CAN BASED AUTOMOTIVE DASHBOARD (ECU2).
Description : This project implements ECU2 functionality in an automotive
              embedded system using CAN communication. The system reads
              engine RPM from the ADC module and indicator status from
              digital switches, then transmits the processed data over
              the CAN bus to other ECU3 for vehicle status monitoring.


-------------------- ECU2 WORK FLOW --------------------

Step 1 : Initialize CAN module (Used for transmitting RPM and indicator data)
         Initialize ADC module (Used to read analog RPM sensor values)
         Initialize Digital Keypad (Used to detect left and right indicator switches)
Step 2 : Read engine RPM  (ADC reads analog voltage from potentiometer/sensor and converts it into digital value)
         Convert ADC value into RPM (ADC range is scaled into engine RPM range)      
Step 3 : Read indicator status (Digital keypad detects left/right indicator switch)
         Process indicator value (Indicator values are processed as: 0 -> OFF, 1 -> RIGHT, 2 -> LEFT)
Step 4 : Convert RPM value into string (RPM integer value is converted into character array for CAN transmission)
         Convert indicator value into character (Indicator number is converted into ASCII format using + '0')
Step 5 : Transmit RPM data through CAN (RPM message with RPM_MSG_ID is transmitted to CAN bus)
          Transmit indicator data through CAN (Indicator message with INDICATOR_MSG_ID is transmitted to CAN bus)
Step 6 : Repeat continuously (Continuous vehicle status monitoring)
          
 */

void main(void)
{
    unsigned int adc_val;
    uint16_t rpm;
    uint8_t indi;
    char rpm_str[6];     // to store speed as string
    char indicator[2]; 
    
    // Initializations
    init_can();
    init_adc();
    init_digital_keypad();
    
    //Used for this to print in CLCD or UART
    //init_clcd();
    //init_matrix_keypad();
    
    __delay_ms(100);   
   
    while (1)
    {
        // Get values from functions
        rpm = get_rpm();
        indi = get_indicator();
        
        //Manual conversion (int -> string)
        rpm_str[0] = (rpm / 1000) + '0';          // thousands
        rpm_str[1] = ((rpm / 100) % 10) + '0';    // hundreds
        rpm_str[2] = ((rpm / 10) % 10) + '0';     // tens
        rpm_str[3] = (rpm % 10) + '0';            // units
        rpm_str[4] = '\0';
        
        indicator[0] = indi+'0';
        indicator[1] = '\0';
        
        /* Print on CLCD
        clcd_print("RPM:", 0x80);           // First line            
        clcd_print(rpm_str, 0x84);   */
        
        
        can_transmit(RPM_MSG_ID, rpm_str, 4);
        __delay_ms(25);
        can_transmit(INDICATOR_MSG_ID, indicator, 1);
        __delay_ms(25);
        
        //clcd_print("   ", 0xC6);
     
    }
}
