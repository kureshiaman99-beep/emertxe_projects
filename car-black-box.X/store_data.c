/*
 * File:   store_data.c
 * Author: abc
 *
 * Created on March 11, 2025, 3:57 PM
 */


#include <xc.h>
#include"store_data.h"
#include"newfile.h"
#include"eeprom.h"
void store_data(char arr[])
{
    for(int i=0;i<10;i++)
    {
    external_eeprom_write(i+(lap*10),arr[i]);
    
    }
    lap++;
    if(lap>9)
    {
      for(char i=0;i<90;i++)
    {
      external_eeprom_write(i,external_eeprom_read(i+10));  
    }  
      lap=9;
    }
    
    
}
