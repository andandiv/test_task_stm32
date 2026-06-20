// protocol.h

#include <stdint.h>

typedef struct {
    uint16_t joystick_left;   // Raw 12-bit ADC value (0-4095)
    uint16_t joystick_right;  // Raw 12-bit ADC value (0-4095)
    uint8_t  switch_sb;       // 1, 2 or 3
    uint8_t  user_button;     // 0 or 1
    uint8_t  sequence_id;     // Rolling frame counter (0-255)
} CommunicationData_t;

void pack(const CommunicationData_t *p_data, uint8_t *p_output_buf);