#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <stdint.h>

typedef enum {
    TRANSPORT_UART,
} TransportType;

typedef struct {
    int8_t (*transmit)(const uint8_t *p_data, uint16_t length);
} TransportInterface_t;

extern const TransportInterface_t g_uart_transport;

#endif // TRANSPORT_H