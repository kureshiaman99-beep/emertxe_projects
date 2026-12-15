#include "main.h"
#include "submenu.h"
#include "ds1307.h"

void alarm(void){
    // Convert current hour and minutes from ASCII to integer
    unsigned int current_hour = ((time[0] - '0') * 10) + (time[1] - '0');
    unsigned int current_minutes = ((time[3] - '0') * 10) + (time[4] - '0');

    
    unsigned int current_am_pm;
    if (clock_reg[0] & 0x20){
        current_am_pm = 1; // PM
    }
    else{
        current_am_pm = 0; // AM
    }

    // Extract upcoming event time details from upcoming_event array
    unsigned int upcoming_hour = ((upcoming_event[0] - '0') * 10) + (upcoming_event[1] - '0');
    unsigned int upcoming_minutes = ((upcoming_event[2] - '0') * 10) + (upcoming_event[3] - '0');
    unsigned int upcoming_am_pm = upcoming_event[4] - '0'; // 0 = AM, 1 = PM

    // Compare current time with upcoming event
    if(current_hour == upcoming_hour && current_minutes == upcoming_minutes && current_am_pm == upcoming_am_pm){
        RB0 = 1; // Trigger LED
    }
    else{
        RB0 = 0; // No match
    }
}