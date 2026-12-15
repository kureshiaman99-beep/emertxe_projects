#ifndef EXTERNAL_EEPROM_H
#define EXTERNAL_EEPROM_H

#include "main.h"

void external_eeprom_write(unsigned char, unsigned char);
unsigned char external_eeprom_read(unsigned char);

#endif