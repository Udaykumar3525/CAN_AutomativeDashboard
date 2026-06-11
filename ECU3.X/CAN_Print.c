#include <xc.h>
#include "CAN_Print.h"

/* CAN operation mode values*/
typedef enum _CanOpMode {
    /* Use this to access opmode bits */
    e_can_op_mode_normal = 0x00,
    e_can_op_mode_loop = 0x40,
    e_can_op_mode_config = 0x80
} CanOpMode;

/*Configuration function for CAN */
void init_can(void) {
    /* CAN_TX = RB2, CAN_RX = RB3 */
    TRISB2 = 0; /* CAN TX */
    TRISB3 = 1; /* CAN RX */

    /* Enter CAN module into config mode */
    /* clear previous mode */
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_config); /* set new mode */

    /* Wait untill desired mode is set */
    while (CANSTAT != 0x80);

    /* Enter CAN module into Mode 0 */
    ECANCON = 0x00;

    /* Initialize CAN Timing 8MHz */
    BRGCON1 = 0xE1; /* 1110 0001, SJW=4, TQ, BRP 4 */
    BRGCON2 = 0x1B; /* 0001 1011, SEG2PHTS 1 sampled once PS1=4TQ PropagationT 4TQ */
    BRGCON3 = 0x03; /* 0000 0011, PS2, 4TQ */

    /*
     * Enable Filters
     * Filter 0
     */
    RXFCON0 = 0x00;
    /* Enter CAN module into Loop back mode */
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_normal);

    /* Set Receive Mode for buffers */
    RXB0CON = 0x00;
}

static uint16_t get_msg_id_std(void) {
    uint16_t id = 0;
    id = ((RXB0SIDL >> 5) & 0x7) | (RXB0SIDH << 3);
    return id;
}

/*function for the setting the message id's*/
static void set_msg_id_std(unsigned int id) {
    TXB0SIDL = (id & 0x7) << 5;
    TXB0SIDH = (id >> 3);
}

/*DATA transmission function for Speed and Gear change*/

void can_transmit(uint16_t msg_id, char *data, uint8_t len) {
    uint8_t *ptr;
    TXB0EIDH = 0x00; /* Extended Identifier */
    TXB0EIDL = 0x00; /* Extended Identifier */

    // Set MSG ID
    set_msg_id_std(msg_id);

    // Set data length
    TXB0DLC = len;
    /* Send the data by writing the bytes to individual 
     *  TXB0D0, TXB0D1 .... TXB0D7
     * Max len should be 8 (No error handing here :(
     * */
    ptr = (uint8_t *) & TXB0D0;
    for (int i = 0; i < len; i++) {
        ptr[i] = data[i];
    }
    TXB0REQ = 1; /* Set the buffer to transmit */
}

/* Function to receive CAN bus data
 * len can be zero if no data is available
 * Mandatory for caller to check len before processing
 * */
void can_receive(uint16_t *msg_id, char *data, uint8_t *len) {
    uint8_t *ptr;

    if (RXB0FUL) /* CheckRXB0 */ {
        // Get MSG ID
        *msg_id = get_msg_id_std();
        // Get data length
        *len = RXB0DLC;

        ptr = (uint8_t *) & RXB0D0;
        // Read data
        for (int i = 0; i < *len; i++) {
            data[i] = ptr[i];
        }

        RXB0FUL = 0; // Clear buffer flag
        RXB0IF = 0; // Clear interrupt flag   
        
        return;
    }

    // No data available.
    *len = 0;
}



// -----> CLCD -  Functions definitions To print gear and speed values in CLCD <-----
void clcd_write(unsigned char byte, unsigned char control_bit)
{
	CLCD_RS = control_bit;
	CLCD_PORT = byte;

	CLCD_EN = HI;   //Should be atleast 200ns
	CLCD_EN = LO;

	PORT_DIR = INPUT;
	CLCD_RW = HI;
	CLCD_RS = INSTRUCTION_COMMAND;

	do{
		CLCD_EN = HI;
		CLCD_EN = LO;
	} while (CLCD_BUSY);
    
     //__delay_us(50);     // safe delay

	CLCD_RW = LO;
	PORT_DIR = OUTPUT;
}


void init_clcd()
{
	TRISD = 0x00;    //Set PortD as output port for CLCD data 
	TRISC = TRISC & 0xF8;    //Set PortC as output port for CLCD control
	CLCD_RW = LO;
    __delay_ms(30);    //Startup Time for the CLCD controller
    
    // The CLCD Startup Sequence
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(1); 
    
    CURSOR_HOME;
    __delay_us(100);
    TWO_LINE_5x8_MATRIX_8_BIT;
    __delay_us(100);
    CLEAR_DISP_SCREEN;
    __delay_us(500);
    DISP_ON_AND_CURSOR_OFF;
    __delay_us(100);
}

void clcd_print(const unsigned char *data, unsigned char addr)
{
	clcd_write(addr, INSTRUCTION_COMMAND);
	while (*data != '\0'){
		clcd_write(*data++, DATA_COMMAND);
	}
}

void clcd_putch(const unsigned char data, unsigned char addr)
{
	clcd_write(addr, INSTRUCTION_COMMAND);
	clcd_write(data, DATA_COMMAND);
}