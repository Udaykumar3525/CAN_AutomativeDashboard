#include <xc.h>
#include "CAN_Print.h"

/*
Name        : UdayKumar Upputuri.
Date        : 17-05-2026.
Project     : CAN BASED AUTOMOTIVE DASHBOARD DISPLAY UNIT (ECU3).
Description : This project implements ECU3 functionality as a dashboard
              display unit in an automotive embedded system using CAN
              communication. The system receives speed, gear position,
              RPM, and indicator data from ECU1 & ECU2 through the
              CAN bus and displays the information on a CLCD module.
              Receives CAN messages from multiple ECUs and Identifies 
              received message IDs, if match it will print in CLCD

-------------------- ECU3 WORK FLOW --------------------
Step 1 : Initialize CAN module  (Used to receive data from multiple ECUs)
         Initialize CLCD module (Used to display vehicle parameters)
Step 2 : Wait for CAN message reception (ECU continuously monitors CAN receive buffer)
Step 3 : Receive CAN message  (Receives message ID, data and data length from transmitting ECUs)
Step 4 : Identify received message ID (Checks which ECU data is received using message identifiers)
Step 5 : Display Speed Data (If SPEED_MSG_ID is received, vehicle speed is displayed on CLCD)
         Display Gear Position (If GEAR_MSG_ID is received, current gear position is displayed)
         Display RPM Data (If RPM_MSG_ID is received, engine RPM is displayed on CLCD)
         Display Indicator Status (If INDICATOR_MSG_ID is received, left/right indicator symbol is displayed)
Step 6 : Repeat continuously  (Real-time dashboard monitoring system)
          
*/


void main(void)
{   
    // Initializations
    init_can();
    __delay_ms(100); 
    init_clcd();
    
    //for can transmission
    uint16_t msg_ID;       //To store speed, gear, indi, rpm msgs ID's, like 0x10
    uint8_t msg_len=0;    //To stores the length, Ex: speed 160, 3chars
    char msg_res[10];     //taking it as string to print in clcd, ex: speed = 160, as string - 160\0

    
 
    while (1)
    {   
        can_receive(&msg_ID, msg_res, &msg_len);
         __delay_ms(100);
         
        switch(msg_ID)
        {
            case SPEED_MSG_ID: {   //Speed data from ECU1 matched with msg_ID in this CAN
                clcd_print("SPD:", 0x80);           // First line
                clcd_print(msg_res, 0x84);

                __delay_ms(25);   // small delay for stability
            }
         
            case GEAR_MSG_ID: {   //Gear data from ECU1 matched with msg_ID in this CAN
                clcd_print("GEAR:", 0xC0);          // Second line
                clcd_print(msg_res, 0xC5);

                __delay_ms(25);   // small delay for stability
            }
         
            case RPM_MSG_ID: {   //RPM data from ECU2 matched with msg_ID in this CAN
                clcd_print("RPM:", 0x88);          // first line
                clcd_print(msg_res, 0x8C);

                __delay_ms(25);   // small delay for stability
            }
         
            case INDICATOR_MSG_ID: {   //Indicator data from ECU2 matched with msg_ID in this CAN
                clcd_print("IND:", 0xC8);          // Second line
                if(msg_res[0] == '1'){
                    clcd_print("-->", 0xCD);
                }
                else if (msg_res[0] == '2'){
                    clcd_print("<--", 0xCD);
                }
                else if (msg_res[0] == '0'){
                    clcd_print("   ", 0xCD);
                }
                __delay_ms(25);   // small delay for stability
            }
        }
    }
}  
