// protocol.c
#include "protocol.h"

#include <stdint.h>

void pack(const CommunicationData_t *p_data, uint8_t *p_output_buf) {

    p_output_buf[0] = 0xAA; //start byte

    // CH0-CH1

    // Data is little endian 12 bits, channel is 10 bits. Thus, we throw away two least significant bits
    // as we cannot contain all data.
    uint16_t ch0 = p_data->joystick_left >> 2; //joystick L
    uint16_t ch1 = p_data->joystick_right >> 2; // joystick R
    uint16_t ch2 = p_data->switch_sb;
    uint16_t ch3 = 0;

    //pack it up in actuall data structure
    p_output_buf[1] = (uint8_t)(0xFF);
    p_output_buf[2] = (uint8_t)(((ch0 >> 8) & 0x03) | ((ch1 & 0x3F) << 2));
    p_output_buf[3] = (uint8_t)(((ch1 >> 6) & 0x0F) | ((ch2 & 0x0F) << 4));
    p_output_buf[4] = (uint8_t)(((ch2 >> 4) & 0x3F) | ((ch3 & 0x03) << 6));
    p_output_buf[5] = (uint8_t)((ch3 >> 2) & 0xFF);

    for (int i = 6; i <= 10; i++) {
        p_output_buf[i] = 0x00;
    }

    uint16_t buttons_field = 0x0000;
    if (p_data->user_button) {
        buttons_field |= (1 << 0);
    }

    p_output_buf[11] = (uint8_t)(buttons_field & 0xFF);
    p_output_buf[12] = 0x00; //we don't have THAT many buttons, so they are always 0 anyway.

    p_output_buf[13] = p_data->sequence_id;

    uint16_t crc = 0;
    for (int i = 1; i <= 13; i++) {
        crc += p_output_buf[i];
    }

    p_output_buf[14] = (uint8_t)(crc & 0xFF);
    p_output_buf[15] = (uint8_t)((crc >> 8) & 0xFF);
    p_output_buf[16] = 0x55;
}
