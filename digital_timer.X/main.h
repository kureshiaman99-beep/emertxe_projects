#ifndef MAIN_H
#define MAIN_H

#include <xc.h>

typedef enum{
    DASHBOARD,
    MENU,
    SET_VIEW_EVENT,
    SET_TIME_DATE,
    SET_EVENT,
    VIEW_EVENT,
    SET_TIME,
    SET_DATE
}Mode;

void init_config(void);
void mode_selection(void);
// Displays the upcoming event in dashboard
void display_upcoming_event(unsigned char *, unsigned int);
// Runs the alarm
void alarm(void);
void dashboard(void);
void menu(unsigned char);

unsigned char mode_flag, mk_key;

#endif