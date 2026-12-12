#ifndef DMA_PRIVATE
#define DMA_PRIVATE

#include "../../../lib/STD_TYPES.h"


#define MDMA1_BASE_ADRESS (0x40026000)
#define MDMA2_BASE_ADRESS (0x40026400)

typedef struct
{
	u32 CR;
	u32 NDTR;
	u32 PAR;
	u32 M0AR;
	u32 M1AR;
	u32 FCR;
}DMA_Stream_t;

typedef struct
{
	u32 LISR;
	u32 HISR;
	u32 LIFCR;
	u32 HIFCR;
	DMA_Stream_t S[8];
}DMA_t;


#define DMA1 ((volatile DMA_t*)MDMA1_BASE_ADRESS)
#define DMA2 ((volatile DMA_t*)MDMA2_BASE_ADRESS)


#define DMA_CHSEL_SHIFT     25
#define DMA_PL_SHIFT        16
#define DMA_MSIZE_SHIFT     13
#define DMA_PSIZE_SHIFT     11
#define DMA_MINC_SHIFT      10
#define DMA_PINC_SHIFT      9
#define DMA_CIRC_SHIFT      8
#define DMA_DIR_SHIFT       6
#define DMA_EN              0

#define DMA_DMDIS_SHIFT     2
#define DMA_FTH_SHIFT       0

#define DMA_1BIT_MASK       0x01
#define DMA_2BIT_MASK       0x03
#define DMA_3BIT_MASK       0x07


#define DMA_TCIE     4
#define DMA_HTIE     3
#define DMA_TEIE     2
#define DMA_DMEIE    1
#define DMA_FEIE     7


#define DMA_TCIF_OFFSET     5
#define DMA_HTIF_OFFSET     4
#define DMA_TEIF_OFFSET     3
#define DMA_DMEIF_OFFSET    2
#define DMA_FEIF_OFFSET     0


#define DMA_STREAM_0_4_FLAG_BASE    0
#define DMA_STREAM_1_5_FLAG_BASE    6
#define DMA_STREAM_2_6_FLAG_BASE    16
#define DMA_STREAM_3_7_FLAG_BASE    22


#define DMA_NDTR_MAX    0xFFFF


#define DMA_ALL_FLAGS_MASK    0x3D

#define DMA_DISABLE_TIMEOUT   100000

#define DMA_MEMCPY_CONTROLLER    DMA_2
#define DMA_MEMCPY_STREAM        DMA_STREAM_0


#endif /* DMA_PRIVATE */
