#include "transport.h"
#include "usart.h"

static int8_t uart_transmit(const uint8_t *p_data, uint16_t length) {
    if (huart1.gState == HAL_UART_STATE_READY) {
        if (HAL_UART_Transmit_DMA(&huart1, (uint8_t*)p_data, length) == HAL_OK) {
            return 0;
        }
    }
    return -1;
}


const TransportInterface_t g_uart_transport = {
    .transmit = uart_transmit,
};