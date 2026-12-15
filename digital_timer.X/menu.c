#include "main.h"
#include "menu.h"
#include "clcd.h"
#include "matrix_keypad.h"

void menu(unsigned char key){
    if(key == MK_SW4){
        if(menu_flag == 0){
            mode_flag = SET_VIEW_EVENT;
        }
        else{
            mode_flag = SET_TIME_DATE;
        }
    }
    else if(key == MK_SW2){
        if(menu_flag == 0){
            menu_flag = 1;
        }
    }
    else if(key == MK_SW1){
        if(menu_flag == 1){
            menu_flag = 0;
        }
    }
    
    if(menu_flag == 0){
        clcd_putch(0x7E, LINE1(0));
        clcd_print("  ", LINE2(0));
    }
    else{
        clcd_print("  ", LINE1(0));
        clcd_putch(0x7E, LINE2(0));
    }
    
    clcd_print(menu_options[menu_index], LINE1(1));
    clcd_print(menu_options[menu_index + 1], LINE2(1));
}