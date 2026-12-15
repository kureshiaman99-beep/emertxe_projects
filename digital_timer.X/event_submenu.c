#include "main.h"
#include "submenu.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "ds1307.h"

void event_submenu(unsigned char key){
    if(mk_key == MK_SW5){
        submenu_flag = 0;
        mode_flag = MENU;
    }
    else if(key == MK_SW4){
        choice = submenu_flag + 4;
        
        if(choice == SET_EVENT){
            event_hour = ((time[0] - 48) * 10) + (time[1] - 48);
            event_minute = ((time[3] - 48) * 10) + (time[4] - 48);
            event_am_pm = (read_ds1307(HOUR_ADDR) >> 5) & 0x01; //in the hour register, AM/PM is in the 5th bit
            
            mode_flag = SET_EVENT;
        }
        else if(choice == VIEW_EVENT){
            mode_flag = VIEW_EVENT;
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
    
    clcd_print(sub_menu[submenu_index], LINE1(1));
    clcd_print(sub_menu[submenu_index + 1], LINE2(1));
}