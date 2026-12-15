#include "main.h"
#include "menu.h"
#include "submenu.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "ds1307.h"

void set_event(unsigned char key){
    static unsigned delay = 0;
    
    clcd_print("  HH:MM:A/P   ", LINE1(0));
    clcd_print("  ", LINE2(0));
    clcd_putch(':', LINE2(4));
    clcd_putch(':', LINE2(7));
    clcd_putch(' ', LINE2(11));
    clcd_print("   ", LINE2(13));
    
    if(key == MK_SW5){
        time_field = 0;
        mode_flag = SET_VIEW_EVENT;
    }
    else if(key == MK_SW4){
        data_to_store[0] = event_hour;
        data_to_store[1] = event_minute;
        data_to_store[2] = event_am_pm;
//       data_to_store[3] = event_mode;
        
        store_data_ascending(data_to_store);
        
        delay = 0;
       
        time_field = 0;
        submenu_flag = 0;
        menu_flag = 0;
        
        mode_flag = DASHBOARD;
        
    }
    else if(key == MK_SW2){
        time_field = (time_field + 1) % 5;
    }
    else if(key == MK_SW1){
        //Increment hour value
        if(time_field == 1){  // Hour field
            event_hour = (event_hour + 1) % 13;
            
            
            if(event_hour == 0){
                event_hour = 1;
            }
        }
        //Increment minute field
        else if(time_field == 2){ //minute field
            event_minute = (event_minute + 1) % 60;
        }
        //Change AM/PM field
        else if(time_field == 3){ //am/pm field
            event_am_pm = (event_am_pm + 1) % 2;
        }
        //Change mode field
        else if(time_field == 4){  //mode field
            event_mode = (event_mode + 1) % 3;
        }
    }
    //blinking the hour field
    if(time_field == 1 && delay < 200){
        clcd_putch(' ', LINE2(2));
        clcd_putch(' ', LINE2(3));
    }
    else{
        clcd_putch((event_hour / 10) + 48, LINE2(2));
        clcd_putch((event_hour % 10) + 48, LINE2(3));
    }
    //blinking the minutes field
    if(time_field == 2 && delay < 200){
        clcd_putch(' ', LINE2(5));
        clcd_putch(' ', LINE2(6));
    }
    else{
        clcd_putch((event_minute / 10) + 48, LINE2(5));
        clcd_putch((event_minute % 10) + 48, LINE2(6));
    }
    //blinking the AM/PM field
    if(time_field == 3 && delay < 200){
        clcd_print("   ", LINE2(8));
    }
    else{
        
        if(event_am_pm == 0){
            clcd_print("AM ", LINE2(8));
        }
        else if(event_am_pm == 1){
            clcd_print("PM ", LINE2(8));
        }
    }
    //blinking the mode field
    if(time_field == 4 && delay < 200){
        clcd_putch(' ', LINE2(12));
    }
//    else{
//        
//        if(event_mode == 0){
//            clcd_putch('O', LINE2(12));
//        }
//        else if(event_mode == 1){
//            clcd_putch('D', LINE2(12));
//        }
//        else if(event_mode == 2){
//            clcd_putch('W', LINE2(12));
//        }
//    }
    
    delay = (delay + 1) % 400;
}