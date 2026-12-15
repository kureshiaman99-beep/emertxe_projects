/*
 * File:   main.c
 * Author: HP
 *
 * Created on 18 March, 2025, 3:08 PM
 */
#include "main.h"
#include "menu.h"
#include "submenu.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "i2c.h"
#include "ds1307.h"
#include "submenu.h"

void init_config(void){
    TRISB = 0x7F;
    RB0 = 0;
    init_clcd();
    init_matrix_keypad();
    init_i2c();
    init_ds1307();
}

void main(void){
    init_config();
    
    while(1){
        mk_key = read_switches(EDGE_TRIGGER); //reading the key in trigger form
        
        mode_selection();
    }
    return;
}
