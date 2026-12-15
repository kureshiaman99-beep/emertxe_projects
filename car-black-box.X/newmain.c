#include <xc.h>
#include "newfile.h"
#include"eeprom.h"
#include"uart.h"
#include"i2c.h"
#include"ds1307.h"
#include"main1.h"
#include"menu.h"
#include"store_data.h"
char event[][3] = {"ON", "GR","GN", "G1", "G2", "G3", "G4", "G5", "C "};
char arr[10];
//unsigned char lap;
char menu1[][16] = {" view log       ", " download log  ", " clear log     ", " set time      "};

void init_matrix_keypad(void) {
    /* Config PORTB as digital */
    ADCON1 = 0x0F;

    /* Set Rows (RB7 - RB5) as Outputs and Columns (RB4 - RB1) as Inputs */
    TRISB = 0x1E;

    /* Set PORTB input as pull up for columns */
    RBPU = 0;

    MATRIX_KEYPAD_PORT = MATRIX_KEYPAD_PORT | 0xE0;
}

unsigned char scan_key(void) {
    ROW1 = LO;
    ROW2 = HI;
    ROW3 = HI;

    if (COL1 == LO) {
        return 1;
    } else if (COL2 == LO) {
        return 4;
    } else if (COL3 == LO) {
        return 7;
    } else if (COL4 == LO) {
        return 10;
    }

    ROW1 = HI;
    ROW2 = LO;
    ROW3 = HI;

    if (COL1 == LO) {
        return 2;
    } else if (COL2 == LO) {
        return 5;
    } else if (COL3 == LO) {
        return 8;
    } else if (COL4 == LO) {
        return 11;
    }

    ROW1 = HI;
    ROW2 = HI;
    ROW3 = LO;
    /* TODO: Why more than 2 times? */
    ROW3 = LO;

    if (COL1 == LO) {
        return 3;
    } else if (COL2 == LO) {
        return 6;
    } else if (COL3 == LO) {
        return 9;
    } else if (COL4 == LO) {
        return 12;
    }

    return 0xFF;
}

unsigned char read_switches(unsigned char detection_type) {
    static unsigned char once = 1, key;

    if (detection_type == STATE_CHANGE) {
        key = scan_key();
        if (key != 0xFF && once) {
            once = 0;
            return key;
        } else if (key == 0xFF) {
            once = 1;
        }
    } else if (detection_type == LEVEL_CHANGE) {
        return scan_key();
    }

    return 0xFF;
}

void clcd_write(unsigned char byte, unsigned char control_bit) {
    CLCD_RS = control_bit;
    CLCD_PORT = byte;

    /* Should be atleast 200ns */
    CLCD_EN = HI;
    CLCD_EN = LO;

    PORT_DIR = INPUT;
    CLCD_RW = HI;
    CLCD_RS = INSTRUCTION_COMMAND;

    do {
        CLCD_EN = HI;
        CLCD_EN = LO;
    } while (CLCD_BUSY);

    CLCD_RW = LO;
    PORT_DIR = OUTPUT;
}

void init_clcd() {
    /* Set PortD as output port for CLCD data */
    TRISD = 0x00;
    /* Set PortC as output port for CLCD control */
    TRISC = TRISC & 0xF8; //rc0=rc1=rc2=0;

    CLCD_RW = LO;


    /* Startup Time for the CLCD controller */
    __delay_ms(30);

    /* The CLCD Startup Sequence */
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    //CLCD write(0x30, 0);
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    __delay_us(1);

    CURSOR_HOME; //clcd write (0x02,0);
    __delay_us(100);
    TWO_LINE_5x8_MATRIX_8_BIT; //clcd write(0x38,0);
    __delay_us(100);
    CLEAR_DISP_SCREEN; //clcd_write(0x01,0)
    __delay_us(500);
    DISP_ON_AND_CURSOR_OFF; //clcd_write(0x0c,0)
    __delay_us(100);
}

void clcd_print(const unsigned char *data, unsigned char addr) {
    clcd_write(addr, INSTRUCTION_COMMAND);
    while (*data != '\0') {
        clcd_write(*data++, DATA_COMMAND);
    }
}

void clcd_putch(const unsigned char data, unsigned char addr) {
    clcd_write(addr, INSTRUCTION_COMMAND);
    clcd_write(data, DATA_COMMAND);
}

void init_adc() {
    CHS3 = 0;
    CHS2 = 1;
    CHS1 = 0;
    CHS0 = 0;

    ADON = 1;

    GO = 0;

    VCFG1 = 0;
    VCFG0 = 0;

    PCFG3 = 1;
    PCFG2 = 0;
    PCFG1 = 1;
    PCFG0 = 0;

    ADFM = 1;

    ADCS2 = 0;
    ADCS1 = 1;
    ADCS0 = 0;

    ACQT2 = 1;
    ACQT1 = 0;
    ACQT0 = 0;
}

unsigned short read_adc() {
    GO = 1;
    while (GO);
    return (ADRESH << 8) | (ADRESL);
}

void init_dashboard(unsigned char MK_key) {

    get_time();
    //unsigned char time[9] = "00:00:00";
    unsigned short adc_val;
    
    
    adc_val = read_adc() / 10.33;

    clcd_print("time      ev  sp", LINE1(0));
    clcd_print(time, LINE2(0));
    clcd_print("  ",LINE2(12));
    clcd_putch(adc_val / 10 + '0', LINE2(14));
    clcd_putch(adc_val % 10 + '0', LINE2(15));
    arr[0] = time[0];
    arr[1] = time[1];
    arr[2] = time[3];
    arr[3] = time[4];
    arr[4] = time[6];
    arr[5] = time[7];
    arr[8] = (adc_val/10)+48;
    arr[9] = (adc_val%10)+48;
    
    if (MK_key == MK_SW1) {
        event_index = 8;
        arr[6] = event[event_index][0];
        arr[7] = event[event_index][1];
        store_data(arr);
        
    }
    else if (MK_key == MK_SW2) {
        
        if(event_index == 8)
        {
            event_index = 2;
        }
        else if (event_index < 7) {
            ++event_index;
        } 
        arr[6] = event[event_index][0];
        arr[7] = event[event_index][1];
        store_data(arr);
    } else if (MK_key == MK_SW3) {
        if(event_index == 8)
        {
            event_index = 2;
        }
        else if (event_index > 1) {
            --event_index;
        } 
        arr[6] = event[event_index][0];
        arr[7] = event[event_index][1];
        store_data(arr);
    } 
    clcd_print("  ",LINE2(8));
    clcd_print(event[event_index], LINE2(10));
        

    

}

void init_menu(unsigned char MK_key) {
    static char star_flag = 0;
    static char menu_index = 0;
    
     
    unsigned int i;
    if (MK_key == MK_SW3)
    {
        if (star_flag == 0) {
            star_flag = 1;
        } else if(menu_index < 2){
            menu_index++;
        }


    }
    if (MK_key == MK_SW2)
    {
        if (star_flag) {
            star_flag = 0;
        } else if(menu_index>0){
            menu_index--;
        }

    }

    clcd_print(menu1[menu_index], LINE1(1));
    clcd_print(menu1[menu_index + 1], LINE2(1));
    if (star_flag == 0) {
        clcd_putch('*', LINE1(0));
        clcd_putch(' ', LINE2(0));
    } else {
        clcd_putch(' ', LINE1(0));
        clcd_putch('*', LINE2(0));
    }
    unsigned int select_line;
    select_line = menu_index+star_flag+2;
    if(MK_key==MK_SW4)
    {
      if(select_line == 2){
          status = view;
      }
      else if(select_line == 3)
      {
          status = download;
      }
      else if(select_line == 4)
      {
         status = clear;   
      }
      else if(select_line == 5)
      {
          hour = (((time[0]-48)*10)+time[1]-48);
          min  = (((time[3]-48)*10)+time[4]-48);
          sec  =(((time[6]-48)*10)+time[7]-48);
          status = set;
      }
    }
}
