#ifndef SUBMENU_H
#define SUBMENU_H

#include "main.h"

#define STORE_DATA_SIZE  3 // Number of memory locations in external EEPROM to use to store the data

unsigned int power_value(unsigned int, unsigned int);
void store_data_ascending(unsigned char *);

void event_submenu(unsigned char);
void set_event(unsigned char);
void view_event(unsigned char);

void time_date_submenu(unsigned char);
void set_time(unsigned char);
void set_date(unsigned char);

char data_to_store[STORE_DATA_SIZE];
char sub_menu[][16] = {" Set Event     ", " View Event    ", " Set Time      ", " Set Date      "}; 

// To store the event time and mode
unsigned char hour_store[2];
unsigned char minute_store[2];
unsigned char am_pm_store[2];
unsigned char timer_store[2];

// To store the upcoming event
unsigned char upcoming_event[7];

unsigned char submenu_flag, submenu_index, choice;
// Mode denotes the number of times alarm should ring
unsigned char event_hour, event_minute, event_am_pm, event_mode;
// This contains the total number of events 
unsigned char event_count;
// This contains the index of each event
unsigned int data_index;

#endif