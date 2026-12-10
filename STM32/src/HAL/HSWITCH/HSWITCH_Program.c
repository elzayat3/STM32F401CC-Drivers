#include "../../../lib/STD_TYPES.h"

#include "../../../include/MCAL/GPIO/GPIO_Int.h"

#include "../../../include/MCAL/RCC/RCC_Int.h"

#include "../../../include/HAL/HSWITCH/HSWITCH_Cfg.h"

#include "../../../include/HAL/HSWITCH/HSWITCH_Int.h"




extern switch_cfg_t SWITCH_CFG[TOTAL_SWITCHS];

error_t HSWITCH_Init(void)
{
    error_t Loc_enuStatus=OK;
    AHB1_t Loc_enuClock;
    Pin_cfg_t Loc_strPinCfg={0};

    for(u8 i=0;i<TOTAL_SWITCHS && Loc_enuStatus==OK;i++)
    {
        switch(SWITCH_CFG[i].swicth_port)
        {
            case PORTA:Loc_enuClock=RCC_GPIOA; break;
            case PORTB:Loc_enuClock=RCC_GPIOB; break;
            case PORTC:Loc_enuClock=RCC_GPIOC; break;
            case PORTD:Loc_enuClock=RCC_GPIOD; break;
            case PORTE:Loc_enuClock=RCC_GPIOE; break;
            case PORTH:Loc_enuClock=RCC_GPIOH; break;
            default:
                Loc_enuStatus=OUT_OF_RANGE;
            break;
        }

        if(Loc_enuStatus==OK)
        {
            Loc_enuStatus=RCC_AHB1_Control(Loc_enuClock,ON);
        }

        if(Loc_enuStatus==OK)
        {
            Loc_strPinCfg.port=SWITCH_CFG[i].swicth_port;
            Loc_strPinCfg.pin=SWITCH_CFG[i].switch_pin;
            Loc_strPinCfg.mode=INPUT;
            Loc_strPinCfg.pull=SWITCH_CFG[i].switch_pull;

            Loc_enuStatus=GPIO_enuPinInit(&Loc_strPinCfg);
        }
    }

    return Loc_enuStatus;
}


error_t HSWITCH_ReadState(Switch_t Cpy_enuSwitch,switch_state_t*ref_enuState)
{
    error_t Loc_enuStatus=OK;

    if(ref_enuState==NULL)
    {
        Loc_enuStatus=NULL_PTR;
    }

    if(Loc_enuStatus==OK)
    {
        if(Cpy_enuSwitch<SW1 || Cpy_enuSwitch>=TOTAL_SWITCHS)
        {
            Loc_enuStatus=OUT_OF_RANGE;
        }
    }

    if(Loc_enuStatus==OK)
    {
        *ref_enuState=SWITCH_CFG[Cpy_enuSwitch].state;
    }

    return Loc_enuStatus;
}


void HSWITCH_Runnable(void)
{
    value_t Loc_enuPinValue=PIN_Low;
    error_t Loc_enuStatus=OK;

    for(u8 i =0;i<TOTAL_SWITCHS;i++)
    {
        Loc_enuStatus=GPIO_enumReadPin( SWITCH_CFG[i].swicth_port,SWITCH_CFG[i].switch_pin,&Loc_enuPinValue);

        if(Loc_enuStatus!=OK)
        {
            continue;
        }

        switch(SWITCH_CFG[i].state)
        {
            case undefine:
                SWITCH_CFG[i].prev_state=undefine;
                SWITCH_CFG[i].count=1;

                if(Loc_enuPinValue==SWITCH_CFG[i].pressed_state)
                {
                    SWITCH_CFG[i].state=prepressed;
                }
                else
                {
                    SWITCH_CFG[i].state=prerelease;
                }
                break;
            case release:
                if(Loc_enuPinValue==SWITCH_CFG[i].pressed_state)
                {
                    SWITCH_CFG[i].prev_state=release;
                    SWITCH_CFG[i].state=prepressed;
                    SWITCH_CFG[i].count=1;
                }
                break;
            case pressed:
                if(Loc_enuPinValue!=SWITCH_CFG[i].pressed_state)
                {
                    SWITCH_CFG[i].prev_state=pressed;
                    SWITCH_CFG[i].state=prerelease;
                    SWITCH_CFG[i].count=1;
                }
                break;
            case prepressed:
                if(Loc_enuPinValue==SWITCH_CFG[i].pressed_state)
                {
                    SWITCH_CFG[i].count++;

                    if(SWITCH_CFG[i].count>=HSWITCH_DEBOUNCE_TICKS)
                    {
                        SWITCH_CFG[i].state=pressed;
                        SWITCH_CFG[i].count=0;
                    }
                }
                else
                {
                    SWITCH_CFG[i].state=SWITCH_CFG[i].prev_state;
                    SWITCH_CFG[i].count=0;
                }
                break;
            case prerelease:
                if(Loc_enuPinValue!=SWITCH_CFG[i].pressed_state)
                {
                    SWITCH_CFG[i].count++;

                    if(SWITCH_CFG[i].count>=HSWITCH_DEBOUNCE_TICKS)
                    {
                        SWITCH_CFG[i].state=release;
                        SWITCH_CFG[i].count=0;
                    }
                }
                else
                {
                    SWITCH_CFG[i].state=SWITCH_CFG[i].prev_state;
                    SWITCH_CFG[i].count=0;
                }
                break;
            default:
                SWITCH_CFG[i].state=undefine;
                SWITCH_CFG[i].prev_state=undefine;
                SWITCH_CFG[i].count=0;

            break;
        }
    }
}




