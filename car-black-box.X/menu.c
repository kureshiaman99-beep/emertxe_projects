#include <xc.h>
#include"menu.h"
#include"eeprom.h"
#include"newfile.h"
#include"i2c.h"
#include"ds1307.h"
#include"store_data.h"
#include"uart.h"

void view_log(unsigned char MK_key)
{
    clcd_print("   view log     ",LINE1(0));
    int i;
    if(MK_key == MK_SW3)
    {
        i++;
    }
    else if(MK_key == MK_SW2)
    {
        i--;
    }
    
 
        clcd_putch(external_eeprom_read(0+(i*10)),LINE2(0));
        clcd_putch(external_eeprom_read(1+(i*10)),LINE2(1));
        clcd_putch(':',LINE2(2));
        clcd_putch(external_eeprom_read(2+(i*10)),LINE2(3));
        clcd_putch(external_eeprom_read(3+(i*10)),LINE2(4));
        clcd_putch(':',LINE2(5));
        clcd_putch(external_eeprom_read(4+(i*10)),LINE2(6));
        clcd_putch(external_eeprom_read(5+(i*10)),LINE2(7));
        clcd_putch(' ',LINE2(8));
        clcd_putch(external_eeprom_read(6+(i*10)),LINE2(9));
        clcd_putch(external_eeprom_read(7+(i*10)),LINE2(10));
        clcd_putch(' ',LINE2(11));
        clcd_putch(external_eeprom_read(8+(i*10)),LINE2(12));
        clcd_putch(external_eeprom_read(9+(i*10)),LINE2(13));
        clcd_putch(' ',LINE2(14));
        clcd_putch(' ',LINE2(15));
               
        
}
    
void download_log(unsigned char MK_key)
{
    static unsigned int delay = 0;
    while(delay++<=2000)
    {
    clcd_print(" DOWNLOAD LOG ",LINE1(0));
    clcd_print("  SUCCESSFULL ",LINE2(0));
    }
    
    
    static unsigned int i = 0;
    putch(i + 48);
    putch(' ');
    
    if(i<=9)
    {
    putch(external_eeprom_read(0+(i*10)));
    putch(external_eeprom_read(1+(i*10)));
    putch(':');
    putch(external_eeprom_read(2+(i*10)));
    putch(external_eeprom_read(3+(i*10)));
    putch(':');
    putch(external_eeprom_read(4+(i*10)));
    putch(external_eeprom_read(5+(i*10)));
    putch(' ');
    putch(external_eeprom_read(6+(i*10)));
    putch(external_eeprom_read(7+(i*10)));
    putch(' ');
    putch(external_eeprom_read(8+(i*10)));
    putch(external_eeprom_read(9+(i*10)));
    putch(' ');
    putch(' '); 
    }
    puts("\n\r");
    
//    puts("DOWNLOAD LOG ");
//    puts("SUCCESSFULL");
    i++;
    if(i == 10)
    {
        i=0;
        status = menu;
    }
    
    
        
    
    
}
void clear_log()
{
    static unsigned int delay = 0;
    while(delay++<= 2000)
    {
      
    clcd_print("  CLEAR LOG     ",LINE1(0));
    clcd_print("  SUCESSFULLY   ",LINE2(0));
    }
    if(lap>0)
    {
       lap=0; 
    }
    else
    {
        clcd_print("  LAP IS NOT    ",LINE1(0));
        clcd_print(" SUFFIENCIENT   ",LINE2(0));
    }
    
    status = menu;
    
}
void set_time(unsigned char MK_key)
{
    static unsigned delay = 0;
    unsigned int is_move;

clcd_print("    HH:MM:SS    ", LINE1(0));
clcd_print("    ", LINE2(0));
clcd_putch(':', LINE2(6));
clcd_putch(':', LINE2(9));
clcd_print("    ", LINE2(12));

if (MK_key == MK_SW5) 
{
    status = menu;
} 
else if (MK_key == MK_SW4) 
{
    delay = 0;
    is_move = 0;
    // Setting the CH bit of the RTC to stop the clock
    write_ds1307(SEC_ADDR, read_ds1307(SEC_ADDR) | 0x80);

    clock_reg[0] = (clock_reg[0] & 0xF0) | (hour % 10);
    hour = ((hour / 10) << 4) | (clock_reg[0] & 0xCF);
    write_ds1307(HOUR_ADDR, hour);
    //hour=0;
    write_ds1307(MIN_ADDR, ((min / 10) << 4) | (min % 10));

    write_ds1307(SEC_ADDR, ((sec / 10) << 4) | (sec % 10));
    // Clearing the CH bit of the RTC to Start the Clock
    write_ds1307(SEC_ADDR, (read_ds1307(SEC_ADDR) & 0x7F));

    status = menu;
}
else if (MK_key == MK_SW3) 
{
    is_move = (is_move + 1) % 4;
} 
else if (MK_key == MK_SW2)
{
    if (is_move == 1)
    {
        hour = (hour + 1) % 24;
    }
    else if (is_move == 2)
    {
        min = (min + 1) % 60;
    } 
    else if (is_move == 3) 
    {
        sec = (sec + 1) % 60;
    }
}

if (!(is_move == 1 && delay < 200)) 
{
    clcd_putch((hour / 10) + 48, LINE2(4));
    clcd_putch((hour % 10) + 48, LINE2(5));
} 
else
{
    clcd_putch(' ', LINE2(4));
    clcd_putch(' ', LINE2(5));
}

if (!(is_move == 2 && delay < 200)) 
{
    clcd_putch((min / 10) + 48, LINE2(7));
    clcd_putch((min % 10) + 48, LINE2(8));
} 
else 
{
    clcd_putch(' ', LINE2(7));
    clcd_putch(' ', LINE2(8));
}

if (!(is_move == 3 && delay < 200))
{
    clcd_putch((sec / 10) + 48, LINE2(10));
    clcd_putch((sec % 10) + 48, LINE2(11));
} 
else 
{
    clcd_putch(' ', LINE2(10));
    clcd_putch(' ', LINE2(11));
}

delay = (delay + 1) % 400;
}