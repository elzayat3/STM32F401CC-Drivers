#ifndef UART_INT_H
#define UART_INT_H

#include "../../../lib/STD_TYPES.h"

#include "UART_Private.h"

#include "../GPIO/GPIO_Int.h"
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



typedef enum
{
    UART_RX_INTERRUPT,
    UART_TX_INTERRUPT,
    UART_TC_INTERRUPT,
    UART_BREAK_INTERRUPT,
    UART_TOTAL_INTERRUPTS

}UART_Interrupt_t;

typedef enum
{
    UART_INTERRUPT_DISABLE,
    UART_INTERRUPT_ENABLE 

}UART_Int_t; 


typedef enum
{
    UART_DMA_TX,
    UART_DMA_RX

}UART_DMA_Direction_t;

typedef enum
{
    UART_DMA_DISABLE,
    UART_DMA_ENABLE

}UART_DMA_State_t;


error_t UART_Init(uart_t UartNum);

error_t UART_SendByte(uart_t UartNum,u8 data);

error_t UART_ReceiveByte(uart_t UartNum,u8*data);

error_t UART_InterruptEnable(uart_t UartNum,UART_Interrupt_t interrupt);

error_t UART_InterruptDisable(uart_t UartNum,UART_Interrupt_t interrupt);

error_t UART_SetCallback(uart_t UartNum,UART_Interrupt_t interrupt,PTF callback);

error_t isTXE(uart_t UartNum);

error_t isRXNE(uart_t UartNum);

error_t isTC(uart_t UartNum);

error_t isLBD(uart_t UartNum);

error_t UART_DMAControl(uart_t UartNum,UART_DMA_Direction_t Direction,UART_DMA_State_t Enable);

error_t UART_GetDRAddress(uart_t UartNum,u32*Address);




#endif /* UART_INT */
