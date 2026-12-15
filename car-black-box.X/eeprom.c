/*
 * File:   eeprom.c
 * Author: abc
 *
 * Created on March 6, 2025, 7:31 PM
 */


#include "i2c.h"
#include "eeprom.h"

void external_eeprom_write(unsigned char addr, unsigned char data)
{
    i2c_start();
    i2c_write(0xA0);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
    for(unsigned int wait=3000;wait--;);
}

unsigned char external_eeprom_read(unsigned char addr)
{
    i2c_start();
    i2c_write(0xA0);
    i2c_write(addr);
    i2c_rep_start();
    i2c_write(0xA1);
    unsigned char ch=i2c_read();
    i2c_stop();
    return ch;
}