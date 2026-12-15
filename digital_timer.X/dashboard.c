#include "main.h"
#include "submenu.h"
#include "clcd.h"
#include "i2c.h"
#include "ds1307.h"
#include "external_eeprom.h"

void display_upcoming_event(unsigned char *time, unsigned int current_am_pm){
     // Flag to check if any upcoming event is found
    unsigned char event_found = 0;
    
    for(int i = 0; i < event_count; i++){
         // Read stored AM/PM (0 = AM, 1 = PM)
        unsigned int existing_am_pm = external_eeprom_read((i * STORE_DATA_SIZE) + 2);
        
        if(existing_am_pm > current_am_pm){
            // Found an upcoming event with later AM/PM
            
           // Read and display hour
            upcoming_event[0] = '0' + external_eeprom_read(i * STORE_DATA_SIZE) / 10;
            upcoming_event[1] = '0' + external_eeprom_read(i * STORE_DATA_SIZE) % 10;
            
            // Display hour
            clcd_putch(upcoming_event[0], LINE2(6));
            clcd_putch(upcoming_event[1], LINE2(7));
       
            clcd_putch(':', LINE2(8));
            
            // Store minutes
            upcoming_event[2] = '0' + external_eeprom_read((i * STORE_DATA_SIZE) + 1) / 10;
            upcoming_event[3] = '0' + external_eeprom_read((i * STORE_DATA_SIZE) + 1) % 10;
            
            // Display minutes
            clcd_putch(upcoming_event[2], LINE2(9));
            clcd_putch(upcoming_event[3], LINE2(10));
            
            clcd_putch(' ', LINE2(11));
            
            // Since AM/PM > current, it must be PM
            
            // Set and display AM/PM
            upcoming_event[4] = '1';
            
            // Display AM/PM
            clcd_print("PM  ", LINE2(12));
            
            event_found = 1;
            break;
        }
        else if(existing_am_pm == current_am_pm){
            // Same AM/PM, compare hours
            unsigned int existing_hour = external_eeprom_read(i * STORE_DATA_SIZE);
            unsigned int current_hour = (time[0] - '0') * 10 + (time[1] - '0');
            
            // Treat 12 as the lowest for sorting
            if(current_hour == 12 || existing_hour == 12){
                existing_hour = (existing_hour == 12) ? 0 : existing_hour;
                current_hour = (current_hour == 12) ? 0 : current_hour;
            }
            
            if(existing_hour > current_hour){
                // Found upcoming event based on hour
                
                // Store hour
                upcoming_event[0] = '0' + external_eeprom_read(i * STORE_DATA_SIZE) / 10;
                upcoming_event[1] = '0' + external_eeprom_read(i * STORE_DATA_SIZE) % 10;

                // Display hour
                clcd_putch(upcoming_event[0], LINE2(6));
                clcd_putch(upcoming_event[1], LINE2(7));

                clcd_putch(':', LINE2(8));

                // Store minutes
                upcoming_event[2] = '0' + external_eeprom_read((i * STORE_DATA_SIZE) + 1) / 10;
                upcoming_event[3] = '0' + external_eeprom_read((i * STORE_DATA_SIZE) + 1) % 10;

                // Display minutes
                clcd_putch(upcoming_event[2], LINE2(9));
                clcd_putch(upcoming_event[3], LINE2(10));

                clcd_putch(' ', LINE2(11));

                if(existing_am_pm == 0){
                    // Store AM/PM
                    upcoming_event[4] = '0';
                    
                    // Display AM/PM
                    clcd_print("AM  ", LINE2(12));
                }
                else{
                    // Store AM/PM
                    upcoming_event[4] = '1';
                    
                    // Display AM/PM
                    clcd_print("PM  ", LINE2(12));
                }

                event_found = 1;
                break;
            }
            else if(existing_hour == current_hour){
                // Compare minutes
                unsigned int existing_minute = external_eeprom_read((i * STORE_DATA_SIZE) + 1);
                unsigned int current_minute = (time[3] - '0') * 10 + (time[4] - '0');

                if(existing_minute > current_minute){
                    // Upcoming event found based on minutes
                    
                    // Store hour
                    upcoming_event[0] = '0' + external_eeprom_read(i * STORE_DATA_SIZE) / 10;
                    upcoming_event[1] = '0' + external_eeprom_read(i * STORE_DATA_SIZE) % 10;

                    // Display hour
                    clcd_putch(upcoming_event[0], LINE2(6));
                    clcd_putch(upcoming_event[1], LINE2(7));

                    clcd_putch(':', LINE2(8));

                    // Store minutes
                    upcoming_event[2] = '0' + external_eeprom_read((i * STORE_DATA_SIZE) + 1) / 10;
                    upcoming_event[3] = '0' + external_eeprom_read((i * STORE_DATA_SIZE) + 1) % 10;

                    // Display minutes
                    clcd_putch(upcoming_event[2], LINE2(9));
                    clcd_putch(upcoming_event[3], LINE2(10));

                    clcd_putch(' ', LINE2(11));

                    if(existing_am_pm == 0){
                        // Store AM/PM
                        upcoming_event[4] = '0';
                    
                        // Display AM/PM
                        clcd_print("AM  ", LINE2(12));
                    }
                    else{
                        // Store AM/PM
                        upcoming_event[4] = '1';
                        
                        // Display AM/PM
                        clcd_print("PM  ", LINE2(12));
                    }

                    event_found = 1;
                    break;
                }
            }
        }
    }
    
    // If no upcoming event is found
    if(!event_found){
        clcd_print("NO EVENT  ", LINE2(6));
    }
    
    alarm();
}

void dashboard(void){
    get_time();
    get_date();
    
    unsigned char seconds_value = ((time[6] - 48) * 10) + (time[7] - 48); 
    static unsigned char pre_second = 0;
    
    static unsigned char delay = 0;
    
    if(seconds_value != pre_second){
        delay++;
    }
    pre_second = seconds_value;
    
    if(delay < 5){
        clcd_print("DATE ", LINE1(0));
        clcd_print("TIME ", LINE2(0));

        clcd_print(date, LINE1(5));
        clcd_print("   ", LINE1(13));
        
        clcd_print(time, LINE2(5));

        if (clock_reg[0] & 0x20){
            clcd_print(" PM", LINE2(13));
        }
        else{
            clcd_print(" AM", LINE2(13));
        }
    }
    else if(delay >= 5 && delay < 7){
        clcd_print("TIME ", LINE1(0));
        clcd_print(time, LINE1(5));
        
        // Check for AM/PM
        if (clock_reg[0] & 0x20){
            clcd_print(" PM", LINE1(13));
        }
        else{
            clcd_print(" AM", LINE1(13));
        }
        
        if(event_count){
            clcd_print("EVENT ", LINE2(0));
            
            // Check for AM/PM (0 = AM, 1 = PM)
            if (clock_reg[0] & 0x20){
                display_upcoming_event(time, 1);
            }
            else{
                display_upcoming_event(time, 0);
            }
        }
        else{
            clcd_print(" NO EVENT FOUND!", LINE2(0));
        }
    }
    else{
        delay = 0;
    }
    
}