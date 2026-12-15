#include "submenu.h"
#include "external_eeprom.h"

void store_data_ascending(unsigned char *data) {
    if(event_count >= 25){
        event_count = 24;// Prevent exceeding the storage limit
    }
    
    unsigned char i , data_shifting_required = 0;
// Find the correct position to insert the new event
    for (i = 0; i < event_count; i++) {
         // Check if new event is earlier based on AM/PM
        unsigned char existing_am_pm = external_eeprom_read((i * STORE_DATA_SIZE) + 2);

        if (data[2] < existing_am_pm) {
            data_shifting_required = 1;
            break;
        } 
        else if (data[2] == existing_am_pm) {
             // Check hour field if AM/PM is same
            unsigned int existing_hour = external_eeprom_read(i * STORE_DATA_SIZE);
            unsigned int new_hour = data[0];

            if ((new_hour < existing_hour) && (existing_hour != 12)) {
                data_shifting_required = 1;
                break;
            } 
            else if (new_hour == existing_hour) {
                // Check minutes if hour also matches
                unsigned int existing_minutes = external_eeprom_read((i * STORE_DATA_SIZE) + 1);
                unsigned int new_minutes = data[1];

                if (new_minutes < existing_minutes) {
                    data_shifting_required = 1;
                    break;
                }
            }
            else if (new_hour == 12) {
                data_shifting_required = 1;
                break;
            } 
        }
    }

    if (data_shifting_required) {
        // Shift existing events downwards to make space for the new event
        for (int j = event_count - 1; j >= i; j--) {
            for (int k = 0; k < STORE_DATA_SIZE; k++) {
                // Read existing byte
                unsigned char byte = external_eeprom_read((j * STORE_DATA_SIZE) + k);
                // Write to the next slot
                external_eeprom_write(((j + 1) * STORE_DATA_SIZE) + k, byte);
            }
        }
    }

    // Insert new event data at calculated position
    for (int j = 0; j < STORE_DATA_SIZE; j++) {
        external_eeprom_write((i * STORE_DATA_SIZE) + j, data[j]);
    }

    event_count++;
}
