#include "main.h"
#include "menu.h"
#include "submenu.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "ds1307.h"

void set_date(unsigned char key){
    static unsigned delay = 0;
    
    clcd_print("  DD-MM-YY DAY  ", LINE1(0));
    clcd_print("  ", LINE2(0));
    clcd_putch('-', LINE2(4));
    clcd_putch('-', LINE2(7));
    clcd_putch(' ', LINE2(10));
    clcd_print("  ", LINE2(14));
    
    if(key == MK_SW5){
        mode_flag = SET_TIME_DATE;
        date_field = 0;
    }
    else if(key == MK_SW4){
         // Stop RTC by setting CH (Clock Halt) bit
        write_ds1307(SEC_ADDR, read_ds1307(SEC_ADDR) | 0x80);
        
         // Write new values to RTC registers
        write_ds1307(DAY_ADDR, day);
        write_ds1307(DATE_ADDR,((date1 / 10) << 4) | (date1 % 10));
        write_ds1307(MONTH_ADDR,((month / 10) << 4) | (month % 10));
        write_ds1307(YEAR_ADDR,((year / 10) << 4) | (year % 10));
         // Start RTC again by clearing CH bit
        write_ds1307(SEC_ADDR, (read_ds1307(SEC_ADDR) & 0x7F));
        
        delay = 0;
        date_field = 0;
        
        mode_flag = DASHBOARD;
        menu_flag = 0;
        submenu_flag = 0;
    }
    else if(key == MK_SW2){
        date_field = (date_field + 1) % 5;
    }
    else if(key == MK_SW1){
        
        if(date_field == 1){
            date1 = (date1 + 1) % 32;
            if(date1 == 0){
                date1 = 1;
            }
        }
        else if(date_field == 2){
            month = (month + 1) % 13;
            if(month == 0){
                month = 1;
            }
        }
        else if(date_field == 3){
            year = (year + 1) % 100;
        }
        else if(date_field == 4){
            day = (day + 1) % 7;
        }
    }
    //blinking the date field
    if(!(date_field == 1 && delay < 200)){
        clcd_putch((date1 / 10) + 48, LINE2(2));
        clcd_putch((date1 % 10) + 48, LINE2(3));
    }
    else{
        clcd_putch(' ', LINE2(2));
        clcd_putch(' ', LINE2(3));
    }
    //blinking the month field
    if(!(date_field == 2 && delay < 200)){
        clcd_putch((month / 10) + 48, LINE2(5));
        clcd_putch((month % 10) + 48, LINE2(6));
    }
    else{
        clcd_putch(' ', LINE2(5));
        clcd_putch(' ', LINE2(6));
    }
    //blinking the year field
    if(!(date_field == 3 && delay < 200)){
        clcd_putch((year / 10) + 48, LINE2(8));
        clcd_putch((year % 10) + 48, LINE2(9));
    }
    else{
        clcd_putch(' ', LINE2(8));
        clcd_putch(' ', LINE2(9));
    }
    //blinking the day field
    if(!(date_field == 4 && delay < 200)){
        if(day == 0){
            clcd_print("SUN", LINE2(11));
        }
        else if(day == 1){
            clcd_print("MON", LINE2(11));
        }
        else if(day == 2){
            clcd_print("TUE", LINE2(11));
        }
        else if(day == 3){
            clcd_print("WED", LINE2(11));
        }
        else if(day == 4){
            clcd_print("THU", LINE2(11));
        }
        else if(day == 5){
            clcd_print("FRI", LINE2(11));
        }
        else if(day == 6){
            clcd_print("SAT", LINE2(11));
        }
    }
    else{
        clcd_print("   ", LINE2(11));
    }
    
    delay = (delay + 1) % 400;
}
