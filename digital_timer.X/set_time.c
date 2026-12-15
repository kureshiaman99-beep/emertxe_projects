#include "main.h"
#include "menu.h"
#include "submenu.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "ds1307.h"

void set_time(unsigned char key){
    static unsigned delay = 0;

    clcd_print(" HH:MM:SS AM/PM ", LINE1(0));
    clcd_putch(' ', LINE2(0));
    clcd_putch(':', LINE2(3));
    clcd_putch(':', LINE2(6));
    clcd_putch(' ', LINE2(9));

    if(key == MK_SW5){
        mode_flag = SET_TIME_DATE;
        time_field = 0;
    }
    else if(key == MK_SW4){
        // Stop RTC clock (set CH bit)
        write_ds1307(SEC_ADDR, read_ds1307(SEC_ADDR) | 0x80);

        // Convert hour to BCD and add AM/PM flag
        unsigned char bcd_hour = ((hour / 10) << 4) | (hour % 10);
        if(am_pm == 1){  // PM
            bcd_hour |= 0x20;
        } else {         // AM
            bcd_hour &= ~0x20;
        }

        // Write to RTC
        write_ds1307(HOUR_ADDR, bcd_hour);
        write_ds1307(MIN_ADDR, ((minute / 10) << 4) | (minute % 10));
        write_ds1307(SEC_ADDR, ((second / 10) << 4) | (second % 10));

        // Start RTC clock (clear CH bit)
        write_ds1307(SEC_ADDR, read_ds1307(SEC_ADDR) & 0x7F);

        delay = 0;
        time_field = 0;
        menu_flag = 0;
        mode_flag = DASHBOARD;
    }
    else if(key == MK_SW2){
        time_field = (time_field + 1) % 5;
    }
    else if(key == MK_SW1){
        if(time_field == 1){
            hour = (hour + 1) % 13;
            if(hour == 0){
                hour = 1;
            }
        }
        else if(time_field == 2){
            minute = (minute + 1) % 60;
        }
        else if(time_field == 3){
            second = (second + 1) % 60;
        }
        else if(time_field == 4){
            am_pm = (am_pm + 1) % 2;
        }
    }

    // Blink hour
    if(!(time_field == 1 && delay < 200)){
        clcd_putch((hour / 10) + '0', LINE2(1));
        clcd_putch((hour % 10) + '0', LINE2(2));
    }
    else{
        clcd_putch(' ', LINE2(1));
        clcd_putch(' ', LINE2(2));
    }

    // Blink minute
    if(!(time_field == 2 && delay < 200)){
        clcd_putch((minute / 10) + '0', LINE2(4));
        clcd_putch((minute % 10) + '0', LINE2(5));
    }
    else{
        clcd_putch(' ', LINE2(4));
        clcd_putch(' ', LINE2(5));
    }

    // Blink second
    if(!(time_field == 3 && delay < 200)){
        clcd_putch((second / 10) + '0', LINE2(7));
        clcd_putch((second % 10) + '0', LINE2(8));
    }
    else{
        clcd_putch(' ', LINE2(7));
        clcd_putch(' ', LINE2(8));
    }

    // Blink AM/PM
    if(!(time_field == 4 && delay < 200)){
        clcd_print(am_pm == 0 ? "AM" : "PM", LINE2(10));
    }
    else{
        clcd_print("  ", LINE2(10));
    }

    delay = (delay + 1) % 400;
}
