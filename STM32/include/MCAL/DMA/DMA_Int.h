#ifndef DMA_INT_H
#define DMA_INT_H


#include "../../../lib/STD_TYPES.h"


typedef enum
{
    DMA_1,
    DMA_2,
    TOTAL_DMA
}dma_t;


typedef enum
{
    DMA_STREAM_0,
    DMA_STREAM_1,
    DMA_STREAM_2,
    DMA_STREAM_3,
    DMA_STREAM_4,
    DMA_STREAM_5,
    DMA_STREAM_6,
    DMA_STREAM_7,
    TOTAL_DMA_STREAMS

}DMA_StreamNum_t;


typedef enum
{
    DMA_CHANNEL_0,
    DMA_CHANNEL_1,
    DMA_CHANNEL_2,
    DMA_CHANNEL_3,
    DMA_CHANNEL_4,
    DMA_CHANNEL_5,
    DMA_CHANNEL_6,
    DMA_CHANNEL_7

}DMA_Channel_t;

typedef enum
{
    DMA_PERIPHERAL_TO_MEMORY,
    DMA_MEMORY_TO_PERIPHERAL,
    DMA_MEMORY_TO_MEMORY

}DMA_Direction_t;

typedef enum
{
    DMA_DATA_SIZE_BYTE, 
    DMA_DATA_SIZE_HALF_WORD,
    DMA_DATA_SIZE_WORD

}DMA_DataSize_t;

typedef enum
{
    DMA_INCREMENT_DISABLE,
    DMA_INCREMENT_ENABLE

}DMA_Increment_t;


typedef enum
{
    DMA_NORMAL_MODE,
    DMA_CIRCULAR_MODE

}DMA_Mode_t;


typedef enum
{
    DMA_PRIORITY_LOW,
    DMA_PRIORITY_MEDIUM,
    DMA_PRIORITY_HIGH,
    DMA_PRIORITY_VERY_HIGH

}DMA_Priority_t;

typedef enum
{
    DMA_DIRECT_MODE,
    DMA_FIFO_MODE

}DMA_FIFO_Mode_t;

typedef enum
{
    DMA_FIFO_1_4_FULL,
    DMA_FIFO_1_2_FULL,
    DMA_FIFO_3_4_FULL,
    DMA_FIFO_FULL

}DMA_FIFO_Threshold_t;

typedef struct
{
    DMA_StreamNum_t Stream;
    DMA_Channel_t Channel;
    DMA_Direction_t Direction;
    DMA_DataSize_t MemoryDataSize;
    DMA_DataSize_t PeripheralDataSize;
    DMA_Increment_t MemoryIncrement;
    DMA_Increment_t PeripheralIncrement;
    DMA_Mode_t Mode;
    DMA_Priority_t Priority;
    DMA_FIFO_Mode_t FIFOMode;
    DMA_FIFO_Threshold_t FIFOThreshold;

}DMA_Cfg_t;

typedef enum
{
    DMA_TC_INTERRUPT,
    DMA_HT_INTERRUPT,
    DMA_TE_INTERRUPT,
    DMA_DME_INTERRUPT,
    DMA_FE_INTERRUPT,
    DMA_TOTAL_INTERRUPTS

}DMA_Interrupt_t;


typedef enum
{
    DMA_INTERRUPT_DISABLE,
    DMA_INTERRUPT_ENABLE

}DMA_Int_t;


typedef enum
{
    DMA_STOP_IDLE,
    DMA_STOP_PENDING

}DMA_StopState_t;







error_t DMA_Configure(dma_t DmaNum,const DMA_Cfg_t*Cfg);

error_t DMA_SetCallback(dma_t DmaNum,DMA_StreamNum_t Stream,DMA_Interrupt_t Interrupt,PTF Callback);


error_t DMA_InterruptEnable(dma_t DmaNum,DMA_StreamNum_t Stream,DMA_Interrupt_t Interrupt);

error_t DMA_InterruptDisable(dma_t DmaNum,DMA_StreamNum_t Stream,DMA_Interrupt_t Interrupt);


error_t DMA_Enable(dma_t DmaNum,DMA_StreamNum_t Stream);

error_t DMA_Disable(dma_t DmaNum,DMA_StreamNum_t Stream);


error_t DMA_memcpy(void*Dst,const void*Src,u32 Size);




#endif /* DMA_INT_H */
