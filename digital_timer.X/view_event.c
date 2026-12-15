#include "main.h"
#include "submenu.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "external_eeprom.h"
#include "ds1307.h"

void view_event(unsigned char key){
    
    
    if(key == MK_SW5){
        data_index = 0;
        mode_flag = SET_VIEW_EVENT;
    }
    
    //Get the stored values from external EEPROM
    hour_store[0] = (external_eeprom_read(data_index * STORE_DATA_SIZE) / 10) + 48;
    hour_store[1] = (external_eeprom_read(data_index * STORE_DATA_SIZE) % 10) + 48;
    
    minute_store[0] = (external_eeprom_read((data_index * STORE_DATA_SIZE) + 1) / 10) + 48;
    minute_store[1] = (external_eeprom_read((data_index * STORE_DATA_SIZE) + 1) % 10) + 48;
    
    am_pm_store[0] = (external_eeprom_read((data_index * STORE_DATA_SIZE) + 2) / 10) + 48;
    am_pm_store[1] = (external_eeprom_read((data_index * STORE_DATA_SIZE) + 2) % 10) + 48;
    
    timer_store[0] = (external_eeprom_read((data_index * STORE_DATA_SIZE) + 3) / 10) + 48;
    timer_store[1] = (external_eeprom_read((data_index * STORE_DATA_SIZE) + 3) % 10) + 48;
    
    clcd_print("*  HH:MM A/P    ", LINE1(0));
    
    if(!event_count){
        clcd_print(" NO EVENT FOUND!", LINE2(0));
    }
    else{
        if(key == MK_SW2){
            if(data_index < event_count - 1){
                data_index++;
            }
        }
        else if(key == MK_SW1){
            if(data_index <= 0){
                data_index = 0;
            }
            else{
                data_index--;
            }
        }
        
        clcd_putch((data_index / 10) + 48, LINE2(0));
        clcd_putch((data_index % 10) + 48, LINE2(1));

        //data from time
        clcd_putch(' ', LINE2(2));
        clcd_putch(hour_store[0], LINE2(3));
        clcd_putch(hour_store[1], LINE2(4));
        clcd_putch(':', LINE2(5));
        clcd_putch(minute_store[0], LINE2(6));
        clcd_putch(minute_store[1], LINE2(7));
        clcd_putch(' ', LINE2(8));

        if(am_pm_store[1] == '0'){
            clcd_print("AM", LINE2(9));
        }
        else{
            clcd_print("PM", LINE2(9));
        }

        clcd_print("  ", LINE2(11));

        //data from mode
        if(timer_store[1] == '0'){
            clcd_putch(' ', LINE2(13));
        }
        else if(timer_store[1] == '1'){
            clcd_putch(' ', LINE2(13));
        }
        else if(timer_store[1] == '2'){
            clcd_putch(' ', LINE2(13));
        }

        clcd_print("  ", LINE2(14));
    }
    
    
}