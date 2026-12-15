#include "main.h"
#include "menu.h"
#include "submenu.h"
#include "matrix_keypad.h"
#include "submenu.h"

void mode_selection(void){
    
    if(mode_flag == DASHBOARD){
        dashboard();

        if(mk_key == MK_SW4){
            mode_flag = MENU;
        }
    }
    else if(mode_flag == MENU){
        menu(mk_key);

        if(mk_key == MK_SW5){
            menu_flag = 0;
            mode_flag = DASHBOARD;
        }
    }
    else if(mode_flag == SET_VIEW_EVENT){
        event_submenu(mk_key);
    }
    else if(mode_flag == SET_TIME_DATE){
        time_date_submenu(mk_key);
    }
    else if(mode_flag == SET_EVENT){
        set_event(mk_key);
    }
    else if(mode_flag == VIEW_EVENT){
        view_event(mk_key);
    }
    else if(mode_flag == SET_TIME){
        set_time(mk_key);
    }
    else if(mode_flag == SET_DATE){
        set_date(mk_key);
    }
}