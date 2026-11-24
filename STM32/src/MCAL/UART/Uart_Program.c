#include "../../../lib/STD_TYPES.h"

#include "../../../include/MCAL/UART/UART_Int.h"

#include "../../../include/MCAL/UART/UART_Private.h"


extern const Uart_Cfg_t Uart_cfg[TOTAL_UART];


static volatile UART_t* UART[TOTAL_UART]={UART1,UART2,UART6};

static error_t UART_Oversmaple(uart_t UartNum)
{
    error_t state=OK;
    if(Uart_cfg[UartNum].OverSampling >UART_OVERSAMPLING_8 || Uart_cfg[UartNum].OverSampling <UART_OVERSAMPLING_16)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        UART[UartNum]->CR1.OVER8=Uart_cfg[UartNum].OverSampling;
    }
    return state;

}
static error_t UART_DateLength(uart_t UartNum)
{
    error_t state=OK;
    if(Uart_cfg[UartNum].WordLength<UART_WORD_LENGTH_8 || Uart_cfg[UartNum].WordLength>UART_WORD_LENGTH_9)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        UART[UartNum]->CR1.M=Uart_cfg[UartNum].WordLength;
    }
    return state;

}

static error_t UART_Parity(uart_t UartNum)
{
    error_t state=OK;
    if(Uart_cfg[UartNum].Parity<UART_PARITY_NONE || Uart_cfg[UartNum].Parity>UART_PARITY_ODD)
    {
        state=OUT_OF_RANGE;
    }
    else
    {

        if(Uart_cfg[UartNum].Parity!=UART_PARITY_NONE)
        {
            UART[UartNum]->CR1.PCE=ACTIVE;
            UART[UartNum]->CR1.PS=Uart_cfg[UartNum].Parity-1;
        }
        else
        {
            UART[UartNum]->CR1.PCE=Uart_cfg[UartNum].Parity;  
        }
    }
    return state;

}

static error_t UART_StopBits(uart_t UartNum)
{
    error_t state=OK;

    if(Uart_cfg[UartNum].StopBits<UART_STOP_BITS_1 || Uart_cfg[UartNum].StopBits>UART_STOP_BITS_1_5)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        UART[UartNum]->CR2 &= ~(STOPBITS_MASK<<STOPBITS_SHIFT);

        UART[UartNum]->CR2 |=Uart_cfg[UartNum].StopBits;
        
    }

    return state;
}

static error_t UART_Mode(uart_t UartNum)
{
    error_t state=OK;
    if(Uart_cfg[UartNum].Mode<UART_MODE_TX || Uart_cfg[UartNum].Mode>UART_MODE_TX_RX)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        if(Uart_cfg[UartNum].Mode==UART_MODE_TX)
        {
            UART[UartNum]->CR1.TE=ACTIVE;
        }
        else if(Uart_cfg[UartNum].Mode==UART_MODE_RX)
        {
            UART[UartNum]->CR1.RE=ACTIVE;
        }
        else
        {
            UART[UartNum]->CR1.TE=ACTIVE;
            UART[UartNum]->CR1.RE=ACTIVE;  
        }
    }
    return state;

}



error_t UART_Init(uart_t UartNum)
{
    error_t state=OK;

    if(UartNum<UART_1 || UartNum >UART_6)
    {
        state=OUT_OF_RANGE;
    }
    if(state==OK)
    {
        state=UART_Oversmaple(UartNum);
    }
    if(state==OK)
    {
        state=UART_DateLength(UartNum);
    }
    if(state==OK)
    {
        state=UART_Parity(UartNum);
    }
    if(state==OK)
    {
        state=UART_StopBits(UartNum);
    }
    if(state==OK)
    {
        state=UART_Mode(UartNum);
    }


    return state;
}
