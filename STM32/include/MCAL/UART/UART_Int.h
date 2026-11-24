#ifndef UART_INT_H
#define UART_INT_H

#include "../../../lib/STD_TYPES.h"

typedef enum
{
    UART_1,
    UART_2,
    UART_6,
    TOTAL_UART
}uart_t;

typedef enum
{
    UART_WORD_LENGTH_8,
    UART_WORD_LENGTH_9

}Uart_WordLength_t;


typedef enum
{
    UART_PARITY_NONE,
    UART_PARITY_EVEN,
    UART_PARITY_ODD

}Uart_Parity_t;


typedef enum
{
    UART_STOP_BITS_1,
    UART_STOP_BITS_0_5,
    UART_STOP_BITS_2,
    UART_STOP_BITS_1_5

} Uart_StopBits_t;


typedef enum
{
    UART_MODE_TX,
    UART_MODE_RX,
    UART_MODE_TX_RX

}Uart_Mode_t;


typedef enum
{
    UART_OVERSAMPLING_16,
    UART_OVERSAMPLING_8

}Uart_OverSampling_t;




typedef struct
{
    u32 BaudRate;
    Uart_WordLength_t WordLength;
    Uart_Parity_t Parity;
    Uart_StopBits_t StopBits;
    Uart_Mode_t Mode;
    Uart_OverSampling_t OverSampling;
}Uart_Cfg_t;


error_t UART_Init(uart_t UartNum);


#endif /* UART_INT */
