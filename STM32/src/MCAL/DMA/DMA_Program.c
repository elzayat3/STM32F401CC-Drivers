#include "../../../lib/STD_TYPES.h"

#include "../../../include/MCAL/DMA/DMA_Int.h"
#include "../../../include/MCAL/DMA/DMA_Private.h"

#include "../../../include/MCAL/NVIC/NVIC_Int.h"


static volatile DMA_t*DMA[TOTAL_DMA]={DMA1,DMA2};

static PTF DMA_Callback[TOTAL_DMA][TOTAL_DMA_STREAMS][DMA_TOTAL_INTERRUPTS];



static const NVIC_IRQ_t DMA_IRQ[TOTAL_DMA][TOTAL_DMA_STREAMS]=
{
    [DMA_1]=
    {
        [DMA_STREAM_0]=IRQ_DMA1_STREAM0,
        [DMA_STREAM_1]=IRQ_DMA1_STREAM1,
        [DMA_STREAM_2]=IRQ_DMA1_STREAM2,
        [DMA_STREAM_3]=IRQ_DMA1_STREAM3,
        [DMA_STREAM_4]=IRQ_DMA1_STREAM4,
        [DMA_STREAM_5]=IRQ_DMA1_STREAM5,
        [DMA_STREAM_6]=IRQ_DMA1_STREAM6,
        [DMA_STREAM_7]=IRQ_DMA1_STREAM7
    },

    [DMA_2]=
    {
        [DMA_STREAM_0]=IRQ_DMA2_STREAM0,
        [DMA_STREAM_1]=IRQ_DMA2_STREAM1,
        [DMA_STREAM_2]=IRQ_DMA2_STREAM2,
        [DMA_STREAM_3]=IRQ_DMA2_STREAM3,
        [DMA_STREAM_4]=IRQ_DMA2_STREAM4,
        [DMA_STREAM_5]=IRQ_DMA2_STREAM5,
        [DMA_STREAM_6]=IRQ_DMA2_STREAM6,
        [DMA_STREAM_7]=IRQ_DMA2_STREAM7
    }
};


static const DMA_Cfg_t DMA_MemcpyCfg=
{
    .Stream=DMA_MEMCPY_STREAM,
    .Channel=DMA_CHANNEL_0,
    .Direction=DMA_MEMORY_TO_MEMORY,
    .MemoryDataSize=DMA_DATA_SIZE_BYTE,
    .PeripheralDataSize=DMA_DATA_SIZE_BYTE,
    .MemoryIncrement=DMA_INCREMENT_ENABLE,
    .PeripheralIncrement=DMA_INCREMENT_ENABLE,
    .Mode=DMA_NORMAL_MODE,
    .Priority=DMA_PRIORITY_MEDIUM,
    .FIFOMode=DMA_FIFO_MODE,
    .FIFOThreshold=DMA_FIFO_FULL
};


static error_t DMA_ValidateConfig(dma_t DmaNum,const DMA_Cfg_t*Cfg)
{
    error_t state=OK;

    if((DmaNum!=DMA_1)&&(DmaNum!=DMA_2))
    {
        state=OUT_OF_RANGE;
    }
    else if(Cfg==NULL)
    {
        state=NULL_PTR;
    }
    else if((u32)Cfg->Stream>(u32)DMA_STREAM_7)
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Cfg->Channel>(u32)DMA_CHANNEL_7)
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Cfg->Direction>(u32)DMA_MEMORY_TO_MEMORY)
    {
        state=OUT_OF_RANGE;
    }
    else if(((u32)Cfg->MemoryDataSize>(u32)DMA_DATA_SIZE_WORD)||((u32)Cfg->PeripheralDataSize>(u32)DMA_DATA_SIZE_WORD))
    {
        state=OUT_OF_RANGE;
    }
    else if(((u32)Cfg->MemoryIncrement>(u32)DMA_INCREMENT_ENABLE)||((u32)Cfg->PeripheralIncrement>(u32)DMA_INCREMENT_ENABLE))
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Cfg->Mode>(u32)DMA_CIRCULAR_MODE)
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Cfg->Priority>(u32)DMA_PRIORITY_VERY_HIGH)
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Cfg->FIFOMode>(u32)DMA_FIFO_MODE)
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Cfg->FIFOThreshold>(u32)DMA_FIFO_FULL)
    {
        state=OUT_OF_RANGE;
    }
    else{;}

    return state;
}

static error_t DMA_ValidateCombination(dma_t DmaNum,const DMA_Cfg_t*Cfg)
{
    error_t state=OK;

    if((Cfg->Direction==DMA_MEMORY_TO_MEMORY)&&(DmaNum!=DMA_2))
    {
        state=OUT_OF_RANGE;
    }
    else if((Cfg->Direction==DMA_MEMORY_TO_MEMORY)&&(Cfg->Mode==DMA_CIRCULAR_MODE))
    {
        state=OUT_OF_RANGE;
    }
    else if((Cfg->Direction==DMA_MEMORY_TO_MEMORY)&&(Cfg->FIFOMode==DMA_DIRECT_MODE))
    {
        state=OUT_OF_RANGE;
    }
    else if((Cfg->FIFOMode==DMA_DIRECT_MODE)&&(Cfg->MemoryDataSize!=Cfg->PeripheralDataSize))
    {
        state=OUT_OF_RANGE;
    }
    return state;
}

static error_t DMA_CheckStreamState(const volatile DMA_Stream_t*Stream)
{
    error_t state=OK;

    if(GET_BIT(Stream->CR,DMA_EN)!=0)
    {
        state=IN_PROGRESS;
    }
    else
    {
        state=OK;
    }

    return state;
}

static void DMA_ChannelConfig(volatile DMA_Stream_t*Stream,DMA_Channel_t Channel)
{
    Stream->CR&=~(DMA_3BIT_MASK<<DMA_CHSEL_SHIFT);

    Stream->CR|=((u32)Channel<<DMA_CHSEL_SHIFT);
}

static void DMA_DirectionConfig(volatile DMA_Stream_t*Stream,DMA_Direction_t Direction)
{
    Stream->CR&=~(DMA_2BIT_MASK<<DMA_DIR_SHIFT);

    Stream->CR|=((u32)Direction<<DMA_DIR_SHIFT);
}

static void DMA_DataSizeConfig(volatile DMA_Stream_t*Stream,const DMA_Cfg_t*Cfg)
{
    Stream->CR&=~(DMA_2BIT_MASK<<DMA_MSIZE_SHIFT);

    Stream->CR|=((u32)Cfg->MemoryDataSize<<DMA_MSIZE_SHIFT);


    Stream->CR&=~(DMA_2BIT_MASK<<DMA_PSIZE_SHIFT);

    Stream->CR|=((u32)Cfg->PeripheralDataSize<<DMA_PSIZE_SHIFT);
}

static void DMA_IncrementConfig(volatile DMA_Stream_t*Stream,const DMA_Cfg_t*Cfg)
{
    Stream->CR&=~(DMA_1BIT_MASK<<DMA_MINC_SHIFT);

    Stream->CR|=((u32)Cfg->MemoryIncrement<<DMA_MINC_SHIFT);


    Stream->CR&=~(DMA_1BIT_MASK<<DMA_PINC_SHIFT);

    Stream->CR|=((u32)Cfg->PeripheralIncrement<<DMA_PINC_SHIFT);
}

static void DMA_ModeConfig(volatile DMA_Stream_t*Stream,DMA_Mode_t Mode)
{
    Stream->CR&=~(DMA_1BIT_MASK<<DMA_CIRC_SHIFT);

    Stream->CR|=((u32)Mode<<DMA_CIRC_SHIFT);
}

static void DMA_PriorityConfig(volatile DMA_Stream_t*Stream,DMA_Priority_t Priority)
{
    Stream->CR&=~(DMA_2BIT_MASK<<DMA_PL_SHIFT);

    Stream->CR|=((u32)Priority<<DMA_PL_SHIFT);
}

static void DMA_FIFOConfig(volatile DMA_Stream_t*Stream,const DMA_Cfg_t*Cfg)
{
    Stream->FCR&=~(DMA_1BIT_MASK<<DMA_DMDIS_SHIFT);

    Stream->FCR|=((u32)Cfg->FIFOMode<<DMA_DMDIS_SHIFT);


    Stream->FCR&=~(DMA_2BIT_MASK<<DMA_FTH_SHIFT);

    if(Cfg->FIFOMode==DMA_FIFO_MODE)
    {
        Stream->FCR|=((u32)Cfg->FIFOThreshold<<DMA_FTH_SHIFT);
    }
}

static error_t DMA_ValidateAlignment(u32 Address,u32 DataSize)
{
    error_t state=OK;

    u32 Alignment=0;

    if(DataSize>(u32)DMA_DATA_SIZE_WORD)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        Alignment=1<<DataSize;

        if((Address%Alignment)!=0)
        {
            state=OUT_OF_RANGE;
        }
    }

    return state;
}

static error_t DMA_ValidateTransfer(const volatile DMA_Stream_t*Stream,u32 PeripheralAddress,u32 MemoryAddress,u32 Size)
{
    error_t state=OK;

    u32 PeripheralSize=0;

    u32 MemorySize=0;

    u32 TotalBytes=0;


    PeripheralSize=(Stream->CR>>DMA_PSIZE_SHIFT)&DMA_2BIT_MASK;

    MemorySize=(Stream->CR>>DMA_MSIZE_SHIFT)&DMA_2BIT_MASK;


    if((Size==0)||(Size>DMA_NDTR_MAX))
    {
        state=OUT_OF_RANGE;
    }

    if(state==OK)
    {
        state=DMA_ValidateAlignment(PeripheralAddress,PeripheralSize);
    }

    if(state==OK)
    {
        state=DMA_ValidateAlignment(MemoryAddress,MemorySize);
    }

    if(state==OK)
    {
        TotalBytes=Size*(1<<PeripheralSize);

        if((TotalBytes%(1<<MemorySize))!=0)
        {
            state=OUT_OF_RANGE;
        }
    }

    return state;
}


static void DMA_ClearAllFlags(dma_t DmaNum,DMA_StreamNum_t Stream)
{
    u8 FlagBase=0;

    u32 Mask=0;

    switch(Stream)
    {
        case DMA_STREAM_0:
        case DMA_STREAM_4:
            FlagBase=DMA_STREAM_0_4_FLAG_BASE;
            break;

        case DMA_STREAM_1:
        case DMA_STREAM_5:
            FlagBase=DMA_STREAM_1_5_FLAG_BASE;
            break;

        case DMA_STREAM_2:
        case DMA_STREAM_6:
            FlagBase=DMA_STREAM_2_6_FLAG_BASE;
            break;

        case DMA_STREAM_3:
        case DMA_STREAM_7:
            FlagBase=DMA_STREAM_3_7_FLAG_BASE;
            break;

        default:
            break;
    }

    Mask=DMA_ALL_FLAGS_MASK<<FlagBase;

    if(Stream<DMA_STREAM_4)
    {
        DMA[DmaNum]->LIFCR=Mask;
    }
    else
    {
        DMA[DmaNum]->HIFCR=Mask;
    }
}

error_t DMA_Configure(dma_t DmaNum,const DMA_Cfg_t*Cfg)
{
    error_t state=OK;

    volatile DMA_Stream_t*Stream=NULL;


    state=DMA_ValidateConfig(DmaNum,Cfg);

    if(state==OK)
    {
        state=DMA_ValidateCombination(DmaNum,Cfg);
    }

    if(state==OK)
    {
        Stream=&DMA[DmaNum]->S[Cfg->Stream];

        state=DMA_CheckStreamState(Stream);
    }

    if(state==OK)
    {

        DMA_ChannelConfig(Stream,Cfg->Channel);

        DMA_DirectionConfig(Stream,Cfg->Direction);

        DMA_DataSizeConfig(Stream,Cfg);

        DMA_IncrementConfig(Stream,Cfg);

        DMA_ModeConfig(Stream,Cfg->Mode);

        DMA_PriorityConfig(Stream,Cfg->Priority);

        DMA_FIFOConfig(Stream,Cfg);
    }

    return state;
}


error_t DMA_SetCallback(dma_t DmaNum,DMA_StreamNum_t Stream,DMA_Interrupt_t Interrupt,PTF Callback)
{
    error_t state=OK;

    if((DmaNum!=DMA_1)&&(DmaNum!=DMA_2))
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Stream>=(u32)TOTAL_DMA_STREAMS)
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Interrupt>=(u32)DMA_TOTAL_INTERRUPTS)
    {
        state=OUT_OF_RANGE;
    }
    else if(Callback==NULL)
    {
        state=NULL_PTR;
    }
    else
    {
        DMA_Callback[DmaNum][Stream][Interrupt]=Callback;
    }

    return state;
}

error_t DMA_SetTransfer(dma_t DmaNum,DMA_StreamNum_t Stream,u32 PeripheralAddress,u32 MemoryAddress,u32 Size)
{
    error_t state=OK;

    volatile DMA_Stream_t*StreamReg=NULL;


    if((DmaNum!=DMA_1)&&(DmaNum!=DMA_2))
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Stream>=(u32)TOTAL_DMA_STREAMS)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        StreamReg=&DMA[DmaNum]->S[Stream];

        state=DMA_CheckStreamState(StreamReg);
    }


    if(state==OK)
    {
        state=DMA_ValidateTransfer(StreamReg,PeripheralAddress,MemoryAddress,Size);
    }


    if(state==OK)
    {
        StreamReg->PAR=PeripheralAddress;

        StreamReg->M0AR=MemoryAddress;

        StreamReg->NDTR=Size;
    }

    return state;
}


error_t DMA_Enable(dma_t DmaNum,DMA_StreamNum_t Stream)
{
    error_t state=OK;

    volatile DMA_Stream_t*StreamReg=NULL;

    if((DmaNum!=DMA_1)&&(DmaNum!=DMA_2))
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Stream>=(u32)TOTAL_DMA_STREAMS)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        StreamReg=&DMA[DmaNum]->S[Stream];

        state=DMA_CheckStreamState(StreamReg);
    }

    if(state==OK)
    {
        if(StreamReg->NDTR==0UL)
        {
            state=OUT_OF_RANGE;
        }
    }

    if(state==OK)
    {
        DMA_ClearAllFlags(DmaNum,Stream);

        SET_BIT(StreamReg->CR,DMA_EN);
    }

    return state;
}


error_t DMA_Disable(dma_t DmaNum,DMA_StreamNum_t Stream)
{
    error_t state=OK;

    u32 Timeout=DMA_DISABLE_TIMEOUT;

    volatile DMA_Stream_t*StreamReg=NULL;

    if((DmaNum!=DMA_1)&&(DmaNum!=DMA_2))
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Stream>=(u32)TOTAL_DMA_STREAMS)
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        StreamReg=&DMA[DmaNum]->S[Stream];

        CLR_BIT(StreamReg->CR,DMA_EN);

        while((GET_BIT(StreamReg->CR,DMA_EN)!=0)&&(Timeout>0))
        {
            Timeout--;
        }

        if(GET_BIT(StreamReg->CR,DMA_EN)!=0)
        {
            state=TIMEOUT;
        }
    }

    return state;
}


error_t DMA_memcpy(void*Dst,const void*Src,u32 Size)
{
    error_t state=OK;

    if((Dst==NULL)||(Src==NULL))
    {
        state=NULL_PTR;
    }
    else if((Size==0)||(Size>DMA_NDTR_MAX))
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        state=DMA_Configure(DMA_MEMCPY_CONTROLLER,&DMA_MemcpyCfg);
    }

    if(state==OK)
    {
        state=DMA_SetTransfer(DMA_MEMCPY_CONTROLLER,DMA_MEMCPY_STREAM,(u32)Src,(u32)Dst,Size);
    }

    if(state==OK)
    {
        state=DMA_Enable(DMA_MEMCPY_CONTROLLER,DMA_MEMCPY_STREAM);
    }

    return state;
}


static void DMA_InterruptHandler(dma_t DmaNum,DMA_StreamNum_t Stream,u8 FlagBase)
{
    volatile u32*StatusReg=NULL;

    volatile u32*ClearReg=NULL;

    volatile DMA_Stream_t*StreamReg=&DMA[DmaNum]->S[Stream];


    if(Stream<DMA_STREAM_4)
    {
        StatusReg=&DMA[DmaNum]->LISR;

        ClearReg=&DMA[DmaNum]->LIFCR;
    }
    else
    {
        StatusReg=&DMA[DmaNum]->HISR;

        ClearReg=&DMA[DmaNum]->HIFCR;
    }


    if((GET_BIT(StreamReg->CR,DMA_TEIE))&&(GET_BIT(*StatusReg,FlagBase+DMA_TEIF_OFFSET)))
    {
        *ClearReg=(1<<(FlagBase+DMA_TEIF_OFFSET));

        if(DMA_Callback[DmaNum][Stream][DMA_TE_INTERRUPT]!=NULL)
        {
            DMA_Callback[DmaNum][Stream][DMA_TE_INTERRUPT]();
        }
    }


    if((GET_BIT(StreamReg->CR,DMA_DMEIE))&&(GET_BIT(*StatusReg,FlagBase+DMA_DMEIF_OFFSET)))
    {
        *ClearReg=(1<<(FlagBase+DMA_DMEIF_OFFSET));

        if(DMA_Callback[DmaNum][Stream][DMA_DME_INTERRUPT]!=NULL)
        {
            DMA_Callback[DmaNum][Stream][DMA_DME_INTERRUPT]();
        }
    }


    if((GET_BIT(StreamReg->FCR,DMA_FEIE))&&(GET_BIT(*StatusReg,FlagBase+DMA_FEIF_OFFSET)))
    {
        *ClearReg=(1<<(FlagBase+DMA_FEIF_OFFSET));

        if(DMA_Callback[DmaNum][Stream][DMA_FE_INTERRUPT]!=NULL)
        {
            DMA_Callback[DmaNum][Stream][DMA_FE_INTERRUPT]();
        }
    }


    if((GET_BIT(StreamReg->CR,DMA_HTIE))&&(GET_BIT(*StatusReg,FlagBase+DMA_HTIF_OFFSET)))
    {
        *ClearReg=(1<<(FlagBase+DMA_HTIF_OFFSET));

        if(DMA_Callback[DmaNum][Stream][DMA_HT_INTERRUPT]!=NULL)
        {
            DMA_Callback[DmaNum][Stream][DMA_HT_INTERRUPT]();
        }
    }


    if((GET_BIT(StreamReg->CR,DMA_TCIE))&&(GET_BIT(*StatusReg,FlagBase+DMA_TCIF_OFFSET)))
    {
        *ClearReg=(1<<(FlagBase+DMA_TCIF_OFFSET));

        if(DMA_Callback[DmaNum][Stream][DMA_TC_INTERRUPT]!=NULL)
        {
            DMA_Callback[DmaNum][Stream][DMA_TC_INTERRUPT]();
        }
    }
}


static error_t DMA_InterruptControl(dma_t DmaNum,DMA_StreamNum_t Stream,DMA_Interrupt_t Interrupt,DMA_Int_t Enable)
{
    error_t state=OK;

    volatile DMA_Stream_t*StreamReg=NULL;

    if((DmaNum!=DMA_1)&&(DmaNum!=DMA_2))
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Stream>=(u32)TOTAL_DMA_STREAMS)
    {
        state=OUT_OF_RANGE;
    }
    else if((u32)Interrupt>=(u32)DMA_TOTAL_INTERRUPTS)
    {
        state=OUT_OF_RANGE;
    }
    else if((Enable!=DMA_INTERRUPT_ENABLE)&&(Enable!=DMA_INTERRUPT_DISABLE))
    {
        state=OUT_OF_RANGE;
    }
    else
    {
        StreamReg=&DMA[DmaNum]->S[Stream];

        if(Enable==DMA_INTERRUPT_ENABLE)
        {
            state=MNVIC_EnableIRQ(DMA_IRQ[DmaNum][Stream]);
        }
    }


    if(state==OK)
    {
        switch(Interrupt)
        {
            case DMA_TC_INTERRUPT:
                StreamReg->CR&=~(1UL<<DMA_TCIE);
                StreamReg->CR|=((u32)Enable<<DMA_TCIE);
                break;

            case DMA_HT_INTERRUPT:
                StreamReg->CR&=~(1UL<<DMA_HTIE);
                StreamReg->CR|=((u32)Enable<<DMA_HTIE);
                break;

            case DMA_TE_INTERRUPT:
                StreamReg->CR&=~(1UL<<DMA_TEIE);
                StreamReg->CR|=((u32)Enable<<DMA_TEIE);
                break;

            case DMA_DME_INTERRUPT:
                StreamReg->CR&=~(1UL<<DMA_DMEIE);
                StreamReg->CR|=((u32)Enable<<DMA_DMEIE);
                break;

            case DMA_FE_INTERRUPT:
                StreamReg->FCR&=~(1UL<<DMA_FEIE);
                StreamReg->FCR|=((u32)Enable<<DMA_FEIE);
                break;

            default:
                state=OUT_OF_RANGE;
                break;
        }
    }

    return state;
}

error_t DMA_InterruptEnable(dma_t DmaNum,DMA_StreamNum_t Stream,DMA_Interrupt_t Interrupt)
{
    error_t state=OK;

    state=DMA_InterruptControl(DmaNum,Stream,Interrupt,DMA_INTERRUPT_ENABLE);

    return state;
}


error_t DMA_InterruptDisable(dma_t DmaNum,DMA_StreamNum_t Stream,DMA_Interrupt_t Interrupt)
{
    error_t state=OK;

    state=DMA_InterruptControl(DmaNum,Stream,Interrupt,DMA_INTERRUPT_DISABLE);

    return state;
}


void DMA1_Stream0_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_0,DMA_STREAM_0_4_FLAG_BASE);
}

void DMA1_Stream1_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_1,DMA_STREAM_1_5_FLAG_BASE);
}

void DMA1_Stream2_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_2,DMA_STREAM_2_6_FLAG_BASE);
}

void DMA1_Stream3_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_3,DMA_STREAM_3_7_FLAG_BASE);
}

void DMA1_Stream4_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_4,DMA_STREAM_0_4_FLAG_BASE);
}

void DMA1_Stream5_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_5,DMA_STREAM_1_5_FLAG_BASE);
}

void DMA1_Stream6_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_6,DMA_STREAM_2_6_FLAG_BASE);
}

void DMA1_Stream7_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_1,DMA_STREAM_7,DMA_STREAM_3_7_FLAG_BASE);
}

void DMA2_Stream0_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_0,DMA_STREAM_0_4_FLAG_BASE);
}

void DMA2_Stream1_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_1,DMA_STREAM_1_5_FLAG_BASE);
}

void DMA2_Stream2_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_2,DMA_STREAM_2_6_FLAG_BASE);
}

void DMA2_Stream3_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_3,DMA_STREAM_3_7_FLAG_BASE);
}

void DMA2_Stream4_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_4,DMA_STREAM_0_4_FLAG_BASE);
}

void DMA2_Stream5_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_5,DMA_STREAM_1_5_FLAG_BASE);
}

void DMA2_Stream6_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_6,DMA_STREAM_2_6_FLAG_BASE);
}

void DMA2_Stream7_IRQHandler(void)
{
    DMA_InterruptHandler(DMA_2,DMA_STREAM_7,DMA_STREAM_3_7_FLAG_BASE);
}





