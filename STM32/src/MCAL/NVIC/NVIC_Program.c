#include "../../../lib/STD_TYPES.h"
#include "../../../include/MCAL/NVIC/NVIC_Int.h"
#include "../../../include/MCAL/NVIC/NVIC_Private.h"


static error_t NVIC_ValidateIRQ(NVIC_IRQ_t IRQn)
{
    error_t status=OUT_OF_RANGE;

    switch(IRQn)
    {
        case IRQ_WWDG:
        case IRQ_PVD:
        case IRQ_TAMP_STAMP:
        case IRQ_RTC_WKUP:
        case IRQ_FLASH:
        case IRQ_RCC:
        case IRQ_EXTI0:
        case IRQ_EXTI1:
        case IRQ_EXTI2:
        case IRQ_EXTI3:
        case IRQ_EXTI4:
        case IRQ_DMA1_STREAM0:
        case IRQ_DMA1_STREAM1:
        case IRQ_DMA1_STREAM2:
        case IRQ_DMA1_STREAM3:
        case IRQ_DMA1_STREAM4:
        case IRQ_DMA1_STREAM5:
        case IRQ_DMA1_STREAM6:
        case IRQ_ADC:
        case IRQ_EXTI9_5:
        case IRQ_TIM1_BRK_TIM9:
        case IRQ_TIM1_UP_TIM10:
        case IRQ_TIM1_TRG_COM_TIM11:
        case IRQ_TIM1_CC:
        case IRQ_TIM2:
        case IRQ_TIM3:
        case IRQ_TIM4:
        case IRQ_I2C1_EV:
        case IRQ_I2C1_ER:
        case IRQ_I2C2_EV:
        case IRQ_I2C2_ER:
        case IRQ_SPI1:
        case IRQ_SPI2:
        case IRQ_USART1:
        case IRQ_USART2:
        case IRQ_EXTI15_10:
        case IRQ_RTC_ALARM:
        case IRQ_OTG_FS_WKUP:
        case IRQ_DMA1_STREAM7:
        case IRQ_SDIO:
        case IRQ_TIM5:
        case IRQ_SPI3:
        case IRQ_DMA2_STREAM0:
        case IRQ_DMA2_STREAM1:
        case IRQ_DMA2_STREAM2:
        case IRQ_DMA2_STREAM3:
        case IRQ_DMA2_STREAM4:
        case IRQ_OTG_FS:
        case IRQ_DMA2_STREAM5:
        case IRQ_DMA2_STREAM6:
        case IRQ_DMA2_STREAM7:
        case IRQ_USART6:
        case IRQ_I2C3_EV:
        case IRQ_I2C3_ER:
        case IRQ_FPU:
        case IRQ_SPI4:
            status=OK;
            break;
        default:
            status=OUT_OF_RANGE;
            break;
    }

    return status;
}

static void NVIC_GetPriorityBits(u32 *GroupBits, u32 *SubBits)
{
    u32 priorityGroup=(SCB_AIRCR >> SCB_AIRCR_PRIGROUP_BIT)&0x7UL;

    *GroupBits=7UL-priorityGroup;

    if(*GroupBits>NVIC_PRIORITY_BITS)
    {
        *GroupBits=NVIC_PRIORITY_BITS;
    }

    *SubBits=NVIC_PRIORITY_BITS-*GroupBits;
}

error_t MNVIC_EnableIRQ(NVIC_IRQ_t IRQn)
{
    error_t status=NVIC_ValidateIRQ(IRQn);

    if(status==OK)
    {
        u32 reg=(u32)IRQn/NVIC_DIV;
        u32 bit=(u32)IRQn%NVIC_DIV;

        MNVIC->ISER[reg]=(1UL<<bit);
    }
    return status;
}

error_t MNVIC_DisableIRQ(NVIC_IRQ_t IRQn)
{
    error_t status=NVIC_ValidateIRQ(IRQn);

    if(status==OK)
    {
        u32 reg=(u32)IRQn/NVIC_DIV;
        u32 bit=(u32)IRQn%NVIC_DIV;

        MNVIC->ICER[reg]=(1UL<<bit);
    }

    return status;
}

error_t MNVIC_SetPendingIRQ(NVIC_IRQ_t IRQn)
{
    error_t status=NVIC_ValidateIRQ(IRQn);

    if(status==OK)
    {
        u32 reg=(u32)IRQn/NVIC_DIV;
        u32 bit=(u32)IRQn%NVIC_DIV;

        MNVIC->ISPR[reg]=(1UL<<bit);
    }

    return status;
}

error_t MNVIC_ClearPendingIRQ(NVIC_IRQ_t IRQn)
{
    error_t status=NVIC_ValidateIRQ(IRQn);

    if(status==OK)
    {
        u32 reg=(u32)IRQn/NVIC_DIV;
        u32 bit=(u32)IRQn%NVIC_DIV;

        MNVIC->ICPR[reg]=(1UL<<bit);
    }

    return status;
}

error_t MNVIC_GetPendingIRQ(NVIC_IRQ_t IRQn, u8 *value)
{
    error_t status=OK;

    if(value==NULL)
    {
        status=NULL_PTR;
    }
    else
    {
        status=NVIC_ValidateIRQ(IRQn);
    }

    if(status==OK)
    {
        u32 reg=(u32)IRQn/NVIC_DIV;
        u32 bit=(u32)IRQn%NVIC_DIV;

        *value=(u8)((MNVIC->ISPR[reg]>>bit)&1UL);
    }

    return status;
}

error_t MNVIC_SetPriority(NVIC_IRQ_t IRQn,u8 GroupPriority,u8 SubPriority)
{
    error_t status=NVIC_ValidateIRQ(IRQn);

    u32 GroupBits=0;
    u32 SubBits=0;

    u32 MaxGroup=0;
    u32 MaxSub=0;

    u32 priority=0;

    if(status==OK)
    {
        NVIC_GetPriorityBits(&GroupBits, &SubBits);

        MaxGroup=(1UL<<GroupBits)-1UL;

        MaxSub=(1UL<<SubBits)-1UL;

        if((GroupPriority>MaxGroup) ||(SubPriority>MaxSub))
        {
            status=OUT_OF_RANGE;
        }
        else
        {
            priority=((u32)GroupPriority<<SubBits)|SubPriority;

            MNVIC->IPR[(u32)IRQn]=(u8)(priority<<NVIC_PRIORITY_SHIFT);
        }
    }

    return status;
}

error_t MNVIC_GetPriority(NVIC_IRQ_t IRQn,u8*GroupPriority,u8*SubPriority)
{
    error_t status=OK;

    u32 GroupBits=0;
    u32 SubBits=0;
    u32 priority=0;
    u32 SubMask=0;

    if((GroupPriority==NULL) || (SubPriority==NULL))
    {
        status=NULL_PTR;
    }
    else
    {
        status=NVIC_ValidateIRQ(IRQn);

        if(status==OK)
        {
            NVIC_GetPriorityBits(&GroupBits, &SubBits);

            priority=(MNVIC->IPR[(u32)IRQn]>>NVIC_PRIORITY_SHIFT)&0x0FUL;

            SubMask=(1UL<<SubBits)-1UL;

            *SubPriority=(u8)(priority&SubMask);

            *GroupPriority=(u8)(priority>>SubBits);
        }
    }

    return status;
}

error_t MNVIC_SetPriorityGrouping(NVIC_Group_t group)
{
    error_t status=OK;

    if((group<Group16Sub0) || (group>Group0Sub16))
    {
        status=OUT_OF_RANGE;
    }
    else
    {
        u32 aircr=SCB_AIRCR;

        aircr &= ~((0xFFFFUL << 16U) | SCB_AIRCR_PRIGROUP_MASK);
        aircr |= SCB_AIRCR_VECTKEY;
        aircr |= ((u32)group << SCB_AIRCR_PRIGROUP_BIT);

        SCB_AIRCR = aircr;
    }

    return status;
}

error_t MNVIC_TriggerSoftwareIRQ(NVIC_IRQ_t IRQn)
{
    error_t status=NVIC_ValidateIRQ(IRQn);

    if(status==OK)
    {
        MNVIC->STIR=((u32)IRQn&NVIC_STIR_INTID_MASK);
    }

    return status;
}
