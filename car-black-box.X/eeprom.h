/* 
 * File:   eeprom.h
 * Author: abc
 *
 * Created on March 6, 2025, 7:30 PM
 */

#ifndef EEPROM_H
#define EEPROM_H



void external_eeprom_write(unsigned char, unsigned char);
unsigned char external_eeprom_read(unsigned char);

#endif