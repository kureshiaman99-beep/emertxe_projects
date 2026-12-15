#include "main.h"
#include "submenu.h"
#include "ds1307.h"
#include "matrix_keypad.h"
#include "clcd.h"

void time_date_submenu(unsigned char key){
    if(mk_key == MK_SW5){
        submenu_flag = 0;
        mode_flag = MENU;
    }
    else if(key == MK_SW4){
        choice = submenu_flag + 6;
        
        if(choice == SET_TIME){
            hour = ((time[0] - 48) * 10) + (time[1] - 48);
            minute = ((time[3] - 48) * 10) + (time[4] - 48);
            second = ((time[6] - 48) * 10) + (time[7] - 48);
            am_pm = (read_ds1307(HOUR_ADDR) >> 5) & 0x01; 
            
            mode_flag = SET_TIME;
        }
        else if(choice == SET_DATE){
            date1 = ((date[0] - 48) * 10) + (date[1] - 48);
            month = ((date[3] - 48) * 10) + (date[4] - 48);
            year = ((date[6] - 48) * 10) + (date[7] - 48);
            day = calender_reg[0] & 0x07;
            
            mode_flag = SET_DATE;
        }
    }
    else if(key == MK_SW2){
        if(submenu_flag == 0){
            submenu_flag = 1;
        }
    }
    else if(key == MK_SW1){
        if(submenu_flag == 1){
            submenu_flag = 0;
        }
    }
    
    if(submenu_flag == 0){
        clcd_putch(0x7E, LINE1(0));
        clcd_print("  ", LINE2(0));
    }
    else{
        clcd_print("  ", LINE1(0));
        clcd_putch(0x7E, LINE2(0));
    }
    
    clcd_print(sub_menu[submenu_index + 2], LINE1(1));
    clcd_print(sub_menu[submenu_index + 3], LINE2(1));
}