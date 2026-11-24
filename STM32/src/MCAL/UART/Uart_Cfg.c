
#include "../../../lib/STD_TYPES.h"

#include "../../../include/MCAL/UART/UART_Int.h"

#include "../../../include/MCAL/UART/UART_Private.h"



const Uart_Cfg_t Uart_cfg[TOTAL_UART]=
{
    [UART_1]=
    {
        .BaudRate=9600,
        .Mode=UART_MODE_TX_RX,
        .OverSampling=UART_OVERSAMPLING_16,
        .Parity=UART_PARITY_NONE,
        .StopBits=UART_STOP_BITS_1,
        .WordLength=UART_WORD_LENGTH_8
    },
    [UART_2]=
    {
        .BaudRate=9600,
        .Mode=UART_MODE_TX_RX,
        .OverSampling=UART_OVERSAMPLING_16,
        .Parity=UART_PARITY_NONE,
        .StopBits=UART_STOP_BITS_1,
        .WordLength=UART_WORD_LENGTH_8
    },
    [UART_6]=
    {
        .BaudRate=9600,
        .Mode=UART_MODE_TX_RX,
        .OverSampling=UART_OVERSAMPLING_16,
        .Parity=UART_PARITY_NONE,
        .StopBits=UART_STOP_BITS_1,
        .WordLength=UART_WORD_LENGTH_8
    },

};


