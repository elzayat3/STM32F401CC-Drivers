#include "../../../lib/STD_TYPES.h"

#include "../../../include/MCAL/UART/UART_Int.h"

#include "../../../include/MCAL/UART/UART_Private.h"

#include "../../../include/MCAL/RCC/RCC_Int.h"

#include "../../../include/MCAL/NVIC/NVIC_Int.h"


extern const Uart_Cfg_t Uart_cfg[TOTAL_UART];

static volatile UART_t* UART[TOTAL_UART]={UART1,UART2,UART6};



static const NVIC_IRQ_t UART_IRQ[TOTAL_UART]=
{
    [UART_1]=IRQ_USART1,
    [UART_2]=IRQ_USART2,
    [UART_6]=IRQ_USART6
};


static PTF UART_Callback[TOTAL_UART][UART_TOTAL_INTERRUPTS];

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

static error_t UART_BuadRate(uart_t UartNum)
{
    error_t state=OK;

    u32 PCLK=0UL;

    u32 baudRate=0UL;

    u32 over8=0UL;

    u32 overSampling=0UL;

    u32 mantissa=0UL;

    u32 fraction=0UL;

    u64 ScaledDIV=0ULL;

    if((UartNum!=UART_1)&&(UartNum!=UART_2)&&(UartNum!=UART_6))
    {
        state=OUT_OF_RANGE;
    }
    else
    {

        if(UartNum==UART_2)
        {
            PCLK=RCC_GetAPBClk_Freq(RCC_APB1_BUS);
        }
        else
        {
            PCLK=RCC_GetAPBClk_Freq(RCC_APB2_BUS);
        }

        baudRate=Uart_cfg[UartNum].BaudRate;

        over8=(u32)UART[UartNum]->CR1.OVER8;
    }


    if(state==OK)
    {
        overSampling=UART_OVERSAMPLE_BASE*(UART_OVERSAMPLE_FACTOR-over8);

        if((baudRate==0UL) ||(baudRate>(PCLK/overSampling)))
        {
            state=OUT_OF_RANGE;
        }
        else
        {

            ScaledDIV=((u64)PCLK*UART_SCALE)/((u64)overSampling*baudRate);

            mantissa=(u32)(ScaledDIV/UART_SCALE);

            fraction=(u32)(ScaledDIV%UART_SCALE);

            fraction=((fraction*overSampling)+(UART_SCALE/UART_ROUNDING_DIV))/UART_SCALE;

            if(fraction==overSampling)
            {
                mantissa++;

                fraction=0UL;
            }

            if((mantissa==0UL)||(mantissa>UART_MANTISSA_MAX))
            {
                state=OUT_OF_RANGE;
            }
            else
            {
                UART[UartNum]->BRR=(mantissa<<UART_MANTISSA_SHIFT)|fraction;
            }
        }
    }
    return state;
}

static error_t UART_InterruptControl(uart_t UartNum,UART_Interrupt_t interrupt,UART_Int_t enable)
{
    error_t state=OK;

    if((UartNum!=UART_1)&&(UartNum!=UART_2)&&(UartNum!=UART_6))
    {
        state=OUT_OF_RANGE;
    }
    else if((interrupt!=UART_RX_INTERRUPT)&&(interrupt!=UART_TX_INTERRUPT)&&(interrupt!=UART_TC_INTERRUPT)&&(interrupt!=UART_BREAK_INTERRUPT))
    {
        state=OUT_OF_RANGE;
    }
    else if((enable!=UART_INTERRUPT_ENABLE)&&(enable!=UART_INTERRUPT_DISABLE))
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        if(enable==UART_INTERRUPT_ENABLE)
        {
            state=MNVIC_EnableIRQ(UART_IRQ[UartNum]);
        }
    }

    if(state==OK)
    {
        switch(interrupt)
        {
            case UART_RX_INTERRUPT:
                UART[UartNum]->CR1.RXNEIE=(u32)enable;
                break;

            case UART_TX_INTERRUPT:
                UART[UartNum]->CR1.TXEIE=(u32)enable;
                break;

            case UART_TC_INTERRUPT:
                UART[UartNum]->CR1.TCIE=(u32)enable;
                break;

            case UART_BREAK_INTERRUPT:
                UART[UartNum]->CR2&=~(1UL<<LBDIE);

                UART[UartNum]->CR2|=((u32)enable<<LBDIE);
            break;

            default:
                state=OUT_OF_RANGE;
                break;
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
    if(state==OK)
    {
        state=UART_BuadRate(UartNum);
    }
    if(state==OK)
    {
        UART[UartNum]->CR1.UE=1;
    }

    return state;
}

error_t UART_SendByte(uart_t UartNum,u8 data)
{
    error_t state=OK;

    if(isTXE(UartNum)==YES)
    {
        UART[UartNum]->DR=data;
    }
    else 
    {
        state=IN_PROGRESS;
    
    }
    return state;
}

error_t UART_ReceiveByte(uart_t UartNum,u8*data)
{
    error_t state=OK;

    if(data!=NULL)
    {
        if(isRXNE(UartNum)==YES)
        {
            *data=UART[UartNum]->DR;
        }
        else 
        {
            state=IN_PROGRESS;
        
        }  
    }
    else
    {
        state=NULL_PTR;
    }


    return state;
}


error_t UART_InterruptEnable(uart_t UartNum,UART_Interrupt_t interrupt)
{
    error_t state=OK;

    state=UART_InterruptControl(UartNum,interrupt,UART_INTERRUPT_ENABLE);

    return state;
}

error_t UART_InterruptDisable(uart_t UartNum,UART_Interrupt_t interrupt)
{
    error_t state=OK;

    state=UART_InterruptControl(UartNum,interrupt,UART_INTERRUPT_DISABLE);

    return state;
}

error_t UART_SetCallback(uart_t UartNum,UART_Interrupt_t interrupt,PTF callback)
{
    error_t state=OK;

    if((UartNum!=UART_1)&&(UartNum!=UART_2)&&(UartNum!=UART_6))
    {
        state=OUT_OF_RANGE;
    }
    else if((interrupt!=UART_RX_INTERRUPT)&&(interrupt!=UART_TX_INTERRUPT)&&(interrupt!=UART_TC_INTERRUPT)&&(interrupt!=UART_BREAK_INTERRUPT))
    {
        state=OUT_OF_RANGE;
    }
    else if(callback==NULL)
    {
        state=NULL_PTR;
    }
    else
    {
        UART_Callback[UartNum][interrupt]=callback;
    }
    return state;
}

error_t isTXE(uart_t UartNum)
{
    error_t state=YES;

    if(GET_BIT(UART[UartNum]->SR,TXE))
    {
        state=YES;
    }
    else
    {
        state=NO;
    }

    return state;
}

error_t isRXNE(uart_t UartNum)
{
    error_t state=YES;

    if(GET_BIT(UART[UartNum]->SR,RXNE))
    {
        state=YES;
    }
    else
    {
        state=NO;
    }
    
    return state;
}

error_t isTC(uart_t UartNum)
{
    error_t state=YES;

    if(GET_BIT(UART[UartNum]->SR,TC))
    {
        state=YES;
    }
    else
    {
        state=NO;
    }
    
    return state;
}

error_t isLBD(uart_t UartNum)
{
    error_t state=NO;

    if(GET_BIT(UART[UartNum]->SR,LBD))
    {
        state=YES;
    }
    else
    {
        state=NO;
    }

    return state;
}

error_t UART_DMAControl(uart_t UartNum,UART_DMA_Direction_t Direction,UART_DMA_State_t Enable)
{
    error_t state=OK;

    if((UartNum!=UART_1)&&(UartNum!=UART_2)&&(UartNum!=UART_6))
    {
        state=OUT_OF_RANGE;
    }
    else if((Direction!=UART_DMA_TX)&&(Direction!=UART_DMA_RX))
    {
        state=OUT_OF_RANGE;
    }
    else if((Enable!=UART_DMA_ENABLE)&&(Enable!=UART_DMA_DISABLE))
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        if(Direction==UART_DMA_TX)
        {
            UART[UartNum]->CR3&=~(1UL<<DMAT);
            UART[UartNum]->CR3|=((u32)Enable<<DMAT);
        }
        else
        {
            UART[UartNum]->CR3&=~(1UL<<DMAR);
            UART[UartNum]->CR3|=((u32)Enable<<DMAR);
        }
    }

    return state;
}

error_t UART_GetDRAddress(uart_t UartNum,u32*Address)
{
    error_t state=OK;

    if((UartNum!=UART_1)&&(UartNum!=UART_2)&&(UartNum!=UART_6))
    {
        state=OUT_OF_RANGE;
    }
    else if(Address==NULL)
    {
        state=NULL_PTR;
    }
    else
    {
        *Address=(u32)&UART[UartNum]->DR;
    }

    return state;
}



static void UART_InterruptHandler(uart_t UartNum)
{
    if((GET_BIT(UART[UartNum]->CR2,LBDIE)==ACTIVE)&&(isLBD(UartNum)==YES))
    {
        UART[UartNum]->SR=UART_SR_RC_W0_MASK&~(1UL<<LBD);

        if(UART_Callback[UartNum][UART_BREAK_INTERRUPT]!=NULL)
        {
            UART_Callback[UartNum][UART_BREAK_INTERRUPT]();
        }
    }

    if((UART[UartNum]->CR1.RXNEIE==ACTIVE)&&(isRXNE(UartNum)==YES))
    {
        if(UART_Callback[UartNum][UART_RX_INTERRUPT]!=NULL)
        {
            UART_Callback[UartNum][UART_RX_INTERRUPT]();
        }
    }

    if((UART[UartNum]->CR1.TXEIE==ACTIVE)&&(isTXE(UartNum)==YES))
    {
        if(UART_Callback[UartNum][UART_TX_INTERRUPT]!=NULL)
        {
            UART_Callback[UartNum][UART_TX_INTERRUPT]();
        }
    }

    if((UART[UartNum]->CR1.TCIE==ACTIVE)&&(isTC(UartNum)==YES))
    {
        if(UART_Callback[UartNum][UART_TC_INTERRUPT]!=NULL)
        {
            UART_Callback[UartNum][UART_TC_INTERRUPT]();
        }
    }
}




void USART1_IRQHandler(void)
{
    UART_InterruptHandler(UART_1);
}


void USART2_IRQHandler(void)
{
    UART_InterruptHandler(UART_2);
}


void USART6_IRQHandler(void)
{
    UART_InterruptHandler(UART_6);
}


