/*
 * File:   main.c
 * Author: abc
 *
 * Created on March 5, 2025, 1:48 PM
 */
#include <xc.h>
#include "newfile.h"
#include"main1.h"
#include"ds1307.h"
#include"i2c.h"
#include"store_data.h"
static void init_config(void)
{
    init_clcd();
    init_adc();
    TRISB=0x00;
    PORTB=0x00;
    init_matrix_keypad();
	init_clcd();
    init_uart();
    init_clcd();
	init_i2c();
	init_ds1307();
    
	clcd_print("  DS1307  TEST  ", LINE1(0));
}


void main(void)
{
    init_config();
    status = dashboard;
    
    while(1)
    {
        
    MK_key = read_switches(STATE_CHANGE);

    if(status == dashboard)
    {
        init_dashboard(MK_key);
        if(MK_key == MK_SW4)
        {
            status = menu;
        }
    }
    else if(status == menu)
    {
//        MK_key=read_switches(STATE_CHANGE);
        init_menu(MK_key);
        if(MK_key == MK_SW5)
    {
        status = dashboard;
    }
    }
    else if(status == view)
    {
        if(lap > 0)
        {
           view_log(MK_key); 
        }
        else
        {
           clcd_print("                ",LINE1(0));
           clcd_print("  FAILURE       ",LINE2(0)); 
        }
       
        
       if(MK_key == MK_SW5)
       {
          status=dashboard;
       }
    }
    else if(status == download)
    { 
        if(lap > 0)
        {
          download_log(MK_key);  
        }
        else
        {
            clcd_print("                ",LINE1(0));
            clcd_print("  FAILURE       ",LINE2(0));
        }
        
        
        
        if(MK_key == MK_SW5 )
        {
            status = dashboard;
        }
            
    }
    else if(status == clear)
    {
        clear_log();
    }
        
    else if(status == set)
    {
        
        set_time(MK_key);
        if( MK_key == MK_SW5 )
       {
          status = dashboard;
       }
        
    }
        
    }
    
    
}