#include <xc.h>
#include "functions1.h"

// -----> Digital Keypad Functions definitions <----- 
void init_digital_keypad(void){
	TRISC = TRISC | INPUT_PINS;
}

unsigned char read_digital_keypad(unsigned char detection_type)
{
	static unsigned char once = 1;

	if (detection_type == STATE_CHANGE)
	{
		if (((KEY_PORT & INPUT_PINS) != ALL_RELEASED) && once){
			once = 0;
			return (KEY_PORT & INPUT_PINS);
		}
		else if ((KEY_PORT & INPUT_PINS) == ALL_RELEASED){
			once = 1;
		}
	}
	else if (detection_type == LEVEL){
		return (KEY_PORT & INPUT_PINS);
	}

	return 0xFF;
}


/* -----> Matrix keypad -  Functions definitions To read gear values <----- 
void init_matrix_keypad(void)
{
	ADCON1 = 0x0F;   //Config PORTB as digital
	TRISB = 0x1E;   //Set Rows (RB7 - RB5) as Outputs and Columns (RB4 - RB1) as Inputs
    //Set PORTB input as pull up for columns
	RBPU = 0;   // making it 1 means giving power supply to 8 pins

	MATRIX_KEYPAD_PORT = MATRIX_KEYPAD_PORT | 0xE0;  //connecting rows to power supply, disconeccting from GND
}

unsigned char scan_key(void)
{
	ROW1 = LO;
	ROW2 = HI;
	ROW3 = HI;
	if (COL1 == LO)          return 1;
	else if (COL2 == LO)     return 4;
	else if (COL3 == LO)     return 7;
	else if (COL4 == LO)     return 10;
    
	ROW1 = HI;
	ROW2 = LO;
	ROW3 = HI;
	if (COL1 == LO)          return 2;
	else if (COL2 == LO)     return 5;
	else if (COL3 == LO)     return 8;
	else if (COL4 == LO)    return 11;

	ROW1 = HI;
	ROW2 = HI;
	ROW3 = LO;
	ROW3 = LO;  //TODO: Why more than 2 times?
    if (COL1 == LO)          return 3;
	else if (COL2 == LO)     return 6;
	else if (COL3 == LO)     return 9;
	else if (COL4 == LO)    return 12;

	return 0xFF;
}

unsigned char read_switches(unsigned char detection_type)
{
	static unsigned char once = 1, key;

	if (detection_type == STATE_CHANGE)
	{
		key = scan_key();
		if(key != 0xFF && once  ){
			once = 0;
			return key;
		}
		else if(key == 0xFF){
			once = 1;
		}
	}
	else if (detection_type == LEVEL_CHANGE){
		return scan_key();
	}

	return 0xFF;
}
*/


/* -----> Sensors - gear and speed Functions definitions <----- */
uint16_t get_speed()
{
    uint16_t adc_val;
    uint16_t speed;

    adc_val = read_adc(CHANNEL4);          // Read ADC (0?1023)
    speed = ((uint32_t)adc_val * 160) / 1023;        // Scale to 0 to 160 (OUTPUT = ADC value X max range / total possibilities which is 1023)
    //1023 × 160 = 163,680 , This exceeds 16-bit limit -> overflow, cast it to 32bit range or use below formula
    //speed = (adc_val)/(1023/160);
    
    return speed;
}

unsigned char get_gear_pos()
{
    static signed char gear = 0;
    unsigned char key;
    key = read_digital_keypad(STATE_CHANGE);   // Read keypad
        
    if (key == SWITCH1)        // Increase gear
        gear++;

    else if (key == SWITCH2)   // Decrease gear
        gear--;
    
    return gear;
}




/* -----> CLCD -  Functions definitions To print gear and speed values in CLCD <-----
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
*/



/* -----> ADC Functions definitions <----- */
void init_adc(void)
{
	ADFM = 1;   //Selecting right justified ADRES Registers order
    ADCON1 = 0x0E;   // AN0?AN4 analog, rest digital
            
	ACQT2 = 0;  //Acqusition time selection bits Set for 4 Tad
	ACQT1 = 1;
	ACQT0 = 0;

	ADCS0 = 0;  //Selecting the conversion clock of Fosc / 32 -> 1.6usecs -> 1Tad, Our device frequency is 20 MHz
	ADCS1 = 1;
	ADCS2 = 0;

	GODONE = 0;  //Stop the conversion to start with

	VCFG1 = 0;  //Voltage reference bit as VSS
	VCFG0 = 0;  //Voltage reference bit as VDD

	ADRESH = 0;  //Just clearing the ADRESH & ADRESL registers, for time pass
	ADRESL = 0;
    
	ADON = 1;    //Turn ON the ADC module
}

unsigned short read_adc(unsigned char channel)
{    
	ADCON0 = (ADCON0 & 0xC3) | (channel << 2);   //select the channel

    __delay_us(25);   //(acquisition time)
    
	GO = 1;     //Start the conversion
	while (GO);
	return (ADRESH << 8) | ADRESL; 
}



/* -----> UART Functions definitions <----- */
void init_uart(void)
{
	RX_PIN = 1;   //Serial initialization 
	TX_PIN = 0;

	// TXSTA:- Transmitor Status and control Register 9bit TX enable or disable bit
	TX9 = 0;
	TXEN = 1;  //UART Tarsmition enable bit
    
	SYNC = 0;   //Synchronous or Asynchronous mode selection, 0 = Asynchronous
	SENDB = 0;  //Send the Break character bit

	BRGH = 1;    //Low or High baud rate selection bit , 1 = High Baud Rate

	// RCSTA :- Recepition Status and control Register TX/RC7 and RX/RC6 act as serial port 
	SPEN = 1;
	RX9 = 0;   //9bit RX enable or disable bit
	CREN = 1;  //Continous reception enable or disable

	BRG16 = 0;   //BAUDCTL:- Baud rate control register, here 16bit baud generate bit
	 
	SPBRG = 10;  // Baud Rate Setting Register Set to 10 for 115200, 64 for 19200 and 129 for 9600

	TXIF = 0;    //TX interrupt flag bit
	RCIF = 0;    //RX interrupt enable bit
}

void putch(unsigned char byte) 
{
	// Output one byte - Set when register is empty
	while(!TXIF){
		continue;
    }
	TXIF = 0;
	TXREG = byte;
} 

int puts(const char *s)
{
	while(*s){
		putch(*s++);	
	}
	return 0;
}

unsigned char getch(void)
{
	// Retrieve one byte - Set when register is not empty
	while(!RCIF){
		continue;
	}
	RCIF = 0;
	return RCREG;
}

unsigned char getche(void)
{
	unsigned char c;
	putch(c = getch());
	return (c);
}




/*File for CAN configuration , setting message id's, Data Transmission, */

/* CAN operation mode values*/
typedef enum _CanOpMode {
    /* Use this to access opmode bits */
    e_can_op_mode_normal = 0x00,
    e_can_op_mode_loop = 0x40,
    e_can_op_mode_config = 0x80
} CanOpMode;

/*Configuration function for CAN */
void init_can(void) {
    //CAN_TX = RB2, CAN_RX = RB3
    TRISB2 = 0;  // CAN TX 
    TRISB3 = 1; // CAN RX 

    /* Enter CAN module into config mode */
    /* clear previous mode */
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_config);    /* set new mode */

    while (CANSTAT != 0x80);     //Wait until desired mode is set

    /* Enter CAN module into Mode 0 */
    ECANCON = 0x00;

    /* Initialize CAN Timing 8MHz */
    BRGCON1 = 0xE1; /* 1110 0001, SJW=4, TQ, BRP 4 */
    BRGCON2 = 0x1B; /* 0001 1011, SEG2PHTS 1 sampled once PS1=4TQ PropagationT 4TQ */
    BRGCON3 = 0x03; /* 0000 0011, PS2, 4TQ */

    RXFCON0 = 0x00;    //Enable Filters - Filter 0
    
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_normal);   //Enter CAN module into Loop back mode

    RXB0CON = 0x00;     //Set Receive Mode for buffers 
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

    set_msg_id_std(msg_id);   //Set MSG ID
    TXB0DLC = len;           // Set data length
    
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
        data[*len] = '\0';

        RXB0FUL = 0; // Clear buffer flag
        RXB0IF = 0; // Clear interrupt flag   
    }

    // No data available.
    *len = 0;
}
