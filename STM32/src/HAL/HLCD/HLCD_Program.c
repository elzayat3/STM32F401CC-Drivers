
#include "../../../lib/STD_TYPES.h"

#include "../../../include/MCAL/GPIO/GPIO_Int.h"

#include "../../../include/MCAL/RCC/RCC_Int.h"

#include "../../../include/SCHED/SCHED_int.h"

#include "../../../include/HAL/HLCD/HLCD_Int.h"

#include "../../../include/HAL/HLCD/HLCD_Cfg.h"

extern const LCD_Cfg_t LCD_Cfg[TOTAL_LCD];

static LCD_Busy_t isbusy=nobusy;

static HLCD_InitSeq_t seq[TOTAL_LCD]={No_Req};

static HLCD_DataSeq_t send_state[TOTAL_LCD]={idle};

static PTF Notify=NULL;

static u8 LCD_Buffer[TOTAL_LCD]={0};

static u16 LCD_WaitCounter[TOTAL_LCD]={0};

static u8 LCD_FunctionStep[TOTAL_LCD]={0};

static u8 LCD_RawNibble[TOTAL_LCD]={0};

static HLCD_TxStep_t LCD_TxStep[TOTAL_LCD]={HLCD_TX_EN_HIGH};

static u8 LCD_SecondNibble[TOTAL_LCD]={0};

static const char *LCD_StringPtr[TOTAL_LCD]={NULL};

static char LCD_NumberBuffer[TOTAL_LCD][HLCD_NUMBER_BUFFER_SIZE];

static HLCD_CustomSeq_t LCD_CustomState[TOTAL_LCD]={custom_idle};

static u8 LCD_CustomPattern[TOTAL_LCD][HLCD_CUSTOM_CHAR_SIZE]={0};

static u8 LCD_CustomIndex[TOTAL_LCD]={0};

static u8 LCD_CustomAddress[TOTAL_LCD]={0};


static TASK LCD_task={
    .TASK_PTR=HLCD_Runnable,
    .TASK_CyclicTime=HLCD_TASK_PERIOD_MS,
    .TASK_FirstDalay=0
};

static error_t HLCD_WriteCommand(Lcd_t Cpy_enuLcd,u8 Cpy_u8Command)
{
    error_t Loc_enuStatus=OK;

    if(Cpy_enuLcd>=TOTAL_LCD)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if(send_state[Cpy_enuLcd]!=idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        LCD_Buffer[Cpy_enuLcd]=Cpy_u8Command;
        send_state[Cpy_enuLcd]=write_cmd;
    }

    return Loc_enuStatus;
}

static error_t HLCD_WriteData(Lcd_t Cpy_enuLcd,u8 Cpy_u8Data)
{
    error_t Loc_enuStatus=OK;

    if(Cpy_enuLcd>=TOTAL_LCD)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if(seq[Cpy_enuLcd]!=Init_Done ||send_state[Cpy_enuLcd]!=idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        LCD_Buffer[Cpy_enuLcd]=Cpy_u8Data;
        send_state[Cpy_enuLcd]=write_data;
    }

    return Loc_enuStatus;
}

static void HLCD_InitPins(Lcd_t lcd)
{
    error_t Loc_enuStatus=OK;

    LCD_Pin_t Loc_strPin;

    Pin_cfg_t Loc_strCfg={
        .mode=OUTPUT,
        .speed=Low_Speed,
        .pull=NOPULL,
        .out=Push_Pull
    };

    for(u8 i=0;i<(LCD_Cfg[lcd].mode+2U) && (Loc_enuStatus==OK);i++)
    {
        if(i==0U)
        {
            Loc_strPin=LCD_Cfg[lcd].RS;
        }
        else if(i==1U)
        {
            Loc_strPin=LCD_Cfg[lcd].EN;
        }
        else
        {
            Loc_strPin=LCD_Cfg[lcd].pins[i-2U];
        }

        AHB1_t Loc_enuPeripheral;

        switch(Loc_strPin.Lcd_port)
        {
            case PORTA: Loc_enuPeripheral=RCC_GPIOA;
                break;
            case PORTB: Loc_enuPeripheral=RCC_GPIOB;
                break;
            case PORTC: Loc_enuPeripheral=RCC_GPIOC;
                break;
            case PORTD: Loc_enuPeripheral=RCC_GPIOD;
                break;
            case PORTE: Loc_enuPeripheral=RCC_GPIOE;
                break;
            case PORTH: Loc_enuPeripheral=RCC_GPIOH;
                break;
            default: Loc_enuStatus=OUT_OF_RANGE;
                break;
        }

        if(Loc_enuStatus==OK)
        {
            Loc_enuStatus=RCC_AHB1_Control(Loc_enuPeripheral,ON);
        }

        if(Loc_enuStatus==OK)
        {
            Loc_enuStatus=GPIO_enumWritePin(Loc_strPin.Lcd_port,Loc_strPin.Lcd_pin,PIN_Low);
        }

        if(Loc_enuStatus==OK)
        {
            Loc_strCfg.port=Loc_strPin.Lcd_port;
            Loc_strCfg.pin=Loc_strPin.Lcd_pin;
            Loc_enuStatus=GPIO_enuPinInit(&Loc_strCfg);
        }
    }

    if(Loc_enuStatus==OK)
    {
        seq[lcd]=power_on_wait;
    }
    else
    {
        seq[lcd]=No_Req;
    }
}


static void HLCD_PowerOnWait(Lcd_t lcd)
{
    LCD_WaitCounter[lcd]++;

    if(LCD_WaitCounter[lcd]>=HLCD_POWER_ON_TICKS)
    {
        LCD_WaitCounter[lcd]=0;
        seq[lcd]=function_set;
    }
}


static void HLCD_FunctionSet(Lcd_t lcd)
{
    error_t Loc_enuStatus=OK;

    u8 Loc_u8Command=0;

    u8 Loc_u8Format=HLCD_FULL_BYTE;

    if(LCD_Cfg[lcd].mode==_4_bit)
    {
        if(LCD_FunctionStep[lcd]==HLCD_FUNCTION_FIRST_STEP)
        {
            Loc_u8Command=HLCD_4BIT_START_NIBBLE;
            Loc_u8Format=HLCD_RAW_NIBBLE;
        }
        else
        {
            Loc_u8Command=HLCD_FUNCTION_SET_4BIT;
        }
    }
    else
    {
        Loc_u8Command=HLCD_FUNCTION_SET_8BIT;
    }

    Loc_enuStatus=HLCD_WriteCommand(lcd,Loc_u8Command);

    if(Loc_enuStatus==OK)
    {
        LCD_RawNibble[lcd]=Loc_u8Format;
        seq[lcd]=function_set_wait;
    }
}
static void HLCD_FunctionSetWait(Lcd_t lcd)
{
    if(send_state[lcd]==done)
    {
        send_state[lcd]=idle;

        if((LCD_Cfg[lcd].mode==_4_bit) &&(LCD_FunctionStep[lcd]==HLCD_FUNCTION_FIRST_STEP))
        {
            LCD_FunctionStep[lcd]=HLCD_FUNCTION_LAST_STEP;
            seq[lcd]=function_set;
        }
        else
        {
            seq[lcd]=displayOnOff;
        }
    }
}


static void HLCD_DisplayOnOff(Lcd_t lcd)
{
    if(HLCD_WriteCommand(lcd,HLCD_DISPLAY_ON)==OK)
    {
        seq[lcd]=displayOnOff_wait;
    }
}

static void HLCD_DisplayOnOffWait(Lcd_t lcd)
{
    if(send_state[lcd]==done)
    {
        send_state[lcd]=idle;
        seq[lcd]=display_clear;
    }
}

static void HLCD_DisplayClear(Lcd_t lcd)
{
    if(HLCD_WriteCommand(lcd,HLCD_DISPLAY_CLEAR)==OK)
    {
        seq[lcd]=display_clear_wait;
    }
}

static void HLCD_DisplayClearWait(Lcd_t lcd)
{
    if(send_state[lcd]==done)
    {
        send_state[lcd]=idle;
        seq[lcd]=EntryModeSet;
    }
}

static void HLCD_EntryModeSet(Lcd_t lcd)
{
    if(send_state[lcd]==idle)
    {
        (void)HLCD_WriteCommand(lcd,HLCD_ENTRY_MODE);
    }
    else if(send_state[lcd]==done)
    {
        send_state[lcd]=idle;
        seq[lcd]=Init_Done;
    }
}


static error_t HLCD_WriteBus(Lcd_t lcd,u8 Cpy_u8Value)
{
    error_t Loc_enuStatus=OK;

    value_t Loc_enuBitValue;

    for(u8 i=0;(i<LCD_Cfg[lcd].mode) && (Loc_enuStatus==OK);i++)
    {
        Loc_enuBitValue=GET_BIT(Cpy_u8Value, i);

        Loc_enuStatus=GPIO_enumWritePin(LCD_Cfg[lcd].pins[i].Lcd_port,LCD_Cfg[lcd].pins[i].Lcd_pin,Loc_enuBitValue);
    }

    return Loc_enuStatus;
}


static void HLCD_SendStart(Lcd_t lcd,value_t Cpy_enuRS)
{
    error_t Loc_enuStatus=OK;

    u8 Loc_u8Value=LCD_Buffer[lcd];

    Loc_enuStatus=GPIO_enumWritePin(LCD_Cfg[lcd].EN.Lcd_port,LCD_Cfg[lcd].EN.Lcd_pin,PIN_Low);

    if(Loc_enuStatus==OK)
    {
        Loc_enuStatus=GPIO_enumWritePin(LCD_Cfg[lcd].RS.Lcd_port,LCD_Cfg[lcd].RS.Lcd_pin,Cpy_enuRS);
    }

    if(LCD_Cfg[lcd].mode==_4_bit)
    {
        if(LCD_RawNibble[lcd]==HLCD_RAW_NIBBLE)
        {
            Loc_u8Value &= HLCD_NIBBLE_MASK;
        }
        else
        {
            Loc_u8Value >>= HLCD_NIBBLE_SHIFT;
        }
    }

    if(Loc_enuStatus==OK)
    {
        Loc_enuStatus=HLCD_WriteBus(lcd,Loc_u8Value);
    }

    if(Loc_enuStatus==OK)
    {
        LCD_SecondNibble[lcd]=0U;
        LCD_TxStep[lcd]=HLCD_TX_EN_HIGH;
        send_state[lcd]=wait;
    }
}


static void HLCD_SendWait(Lcd_t lcd)
{
    error_t Loc_enuStatus=OK;

    switch(LCD_TxStep[lcd])
    {
        case HLCD_TX_EN_HIGH:

            Loc_enuStatus=GPIO_enumWritePin(LCD_Cfg[lcd].EN.Lcd_port,LCD_Cfg[lcd].EN.Lcd_pin,PIN_High);

            if(Loc_enuStatus==OK)
            {
                LCD_TxStep[lcd]=HLCD_TX_EN_LOW;
            }
            break;

        case HLCD_TX_EN_LOW:

            Loc_enuStatus=GPIO_enumWritePin(LCD_Cfg[lcd].EN.Lcd_port,LCD_Cfg[lcd].EN.Lcd_pin,PIN_Low);

            if(Loc_enuStatus==OK)
            {
                if((LCD_Cfg[lcd].mode==_4_bit) &&(LCD_RawNibble[lcd]==HLCD_FULL_BYTE) &&(LCD_SecondNibble[lcd]==0U))
                {
                    LCD_TxStep[lcd]=HLCD_TX_SECOND_NIBBLE;
                }
                else
                {
                    LCD_TxStep[lcd]=HLCD_TX_COMPLETE;
                }
            }
            break;

        case HLCD_TX_SECOND_NIBBLE:

            Loc_enuStatus=HLCD_WriteBus(lcd,LCD_Buffer[lcd]&HLCD_NIBBLE_MASK);

            if(Loc_enuStatus==OK)
            {
                LCD_SecondNibble[lcd]=1U;
                LCD_TxStep[lcd]=HLCD_TX_EN_HIGH;
            }
            break;

        case HLCD_TX_COMPLETE:

            send_state[lcd]=done;
            break;

        default:
            break;
    }
}

static void HLCD_CustomRunnable(Lcd_t lcd)
{
    if(send_state[lcd]==idle)
    {
        switch(LCD_CustomState[lcd])
        {
            case custom_set_address:

                if(HLCD_WriteCommand(lcd,HLCD_CGRAM_ADDRESS+(LCD_CustomAddress[lcd]*HLCD_CUSTOM_CHAR_SIZE))==OK)
                {
                    LCD_CustomState[lcd]=custom_write_pattern;
                }
                break;

            case custom_write_pattern:

                if(LCD_CustomIndex[lcd]<HLCD_CUSTOM_CHAR_SIZE)
                {
                    if(HLCD_WriteData(lcd,LCD_CustomPattern[lcd][LCD_CustomIndex[lcd]])==OK)
                    {
                        LCD_CustomIndex[lcd]++;
                    }
                }
                else
                {
                    LCD_CustomState[lcd]=custom_restore_ddram;
                }
                break;

            case custom_restore_ddram:

                if(HLCD_WriteCommand(lcd,HLCD_DDRAM_ADDRESS)==OK)
                {
                    LCD_CustomState[lcd]=custom_done;
                }
                break;

            case custom_done:

                LCD_CustomState[lcd]=custom_idle;
                break;

            case custom_idle:
            default:
                break;
        }
    }
}


static void SeqSwitch(Lcd_t lcd)
{
    switch(seq[lcd])
    {
        case Init_pins:
            HLCD_InitPins(lcd);
            break;

        case power_on_wait:
            HLCD_PowerOnWait(lcd);
            break;

        case function_set:
            HLCD_FunctionSet(lcd);
            break;

        case function_set_wait:
            HLCD_FunctionSetWait(lcd);
            break;

        case displayOnOff:
            HLCD_DisplayOnOff(lcd);
            break;

        case displayOnOff_wait: 
            HLCD_DisplayOnOffWait(lcd);
            break;

        case display_clear:
            HLCD_DisplayClear(lcd);
            break;

        case display_clear_wait:
            HLCD_DisplayClearWait(lcd);
            break;

        case EntryModeSet:
            HLCD_EntryModeSet(lcd);
            break;

        case Init_Done:
            break;

        case No_Req:
            break;

        default:
            break;
    }
}



static void sendSwitch(Lcd_t lcd)
{
    switch(send_state[lcd])
    {
        case write_cmd:
            HLCD_SendStart(lcd,PIN_Low);
            break;

        case write_data:
            HLCD_SendStart(lcd,PIN_High);
            break;

        case wait:
            HLCD_SendWait(lcd);
            break;

        case done:
            if(seq[lcd]==Init_Done)
            {
                send_state[lcd]=idle;
            }
            break;

        case idle:
        default:
            break;
    }
}

static void HLCD_StringRunnable(Lcd_t lcd)
{
    if((LCD_StringPtr[lcd]!=NULL)&&(send_state[lcd]==idle))
    {
        if(*LCD_StringPtr[lcd]!='\0')
        {
            if(HLCD_WriteData(lcd,(u8)*LCD_StringPtr[lcd])==OK)
            {
                LCD_StringPtr[lcd]++;
            }
        }
        else
        {
            LCD_StringPtr[lcd]=NULL;
        }
    }
}


error_t HLCD_AysncInit(void)
{
    error_t Loc_enuStatus=OK;

    if(isbusy==busy)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        Loc_enuStatus=SCHED_registerRunnable(&LCD_task);
    }

    if(Loc_enuStatus==OK)
    {
        isbusy=busy;
        for(Lcd_t i=LCD1;i<TOTAL_LCD;i++)
        {
            seq[i]=Init_pins;
            send_state[i]=idle;
        }
    }


    return Loc_enuStatus;

}

error_t HLCD_Notify(PTF fun)
{
    error_t Loc_enuStatus=OK;
    if(fun!=NULL)
    {
        Notify=fun;
    }
    else
    {
        Loc_enuStatus=NULL_PTR;
        
    }

    return Loc_enuStatus;

}




void HLCD_Runnable(void)
{
    u8 Loc_u8AllDone=1;

    for(Lcd_t i=LCD1;i<TOTAL_LCD;i++)
    {
        sendSwitch(i);

        if(seq[i]!=Init_Done)
        {
            SeqSwitch(i);
        }

        if(seq[i]!=Init_Done)
        {
            Loc_u8AllDone = 0U;
        }
        else
        {
            HLCD_CustomRunnable(i);
            HLCD_StringRunnable(i);
            
        }
    }

    if((Loc_u8AllDone==1) && (isbusy==busy))
    {
        isbusy=nobusy;

        if(Notify!=NULL)
        {
            Notify();
            Loc_u8AllDone=0;
        }
    }
}

error_t HLCD_WriteChar(Lcd_t Cpy_enuLcd,u8 Cpy_u8Char)
{
    error_t Loc_enuStatus=OK;

    if(Cpy_enuLcd>=TOTAL_LCD)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if(LCD_StringPtr[Cpy_enuLcd]!=NULL || LCD_CustomState[Cpy_enuLcd]!=custom_idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        Loc_enuStatus=HLCD_WriteData(Cpy_enuLcd,Cpy_u8Char);
    }

    return Loc_enuStatus;
}

error_t HLCD_WriteString(Lcd_t Cpy_enuLcd,const char *Cpy_pchString)
{
    error_t Loc_enuStatus=OK;

    if(Cpy_enuLcd>=TOTAL_LCD)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if(Cpy_pchString==NULL)
    {
        Loc_enuStatus=NULL_PTR;
    }
    else if(seq[Cpy_enuLcd]!=Init_Done ||send_state[Cpy_enuLcd]!=idle || LCD_StringPtr[Cpy_enuLcd]!=NULL || LCD_CustomState[Cpy_enuLcd]!=custom_idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else if(*Cpy_pchString!='\0')
    {
        LCD_StringPtr[Cpy_enuLcd]=Cpy_pchString;
    }

    return Loc_enuStatus;
}
error_t HLCD_Clear(Lcd_t Cpy_enuLcd)
{
    error_t Loc_enuStatus=OK;

    if(Cpy_enuLcd>=TOTAL_LCD)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if((seq[Cpy_enuLcd]!=Init_Done) ||(LCD_StringPtr[Cpy_enuLcd]!=NULL)|| LCD_CustomState[Cpy_enuLcd]!=custom_idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        Loc_enuStatus=HLCD_WriteCommand(Cpy_enuLcd,HLCD_DISPLAY_CLEAR);
    }

    return Loc_enuStatus;
}


error_t HLCD_WriteNumber(Lcd_t Cpy_enuLcd, s32 Cpy_s32Number)
{
    error_t Loc_enuStatus=OK;

    u32 Loc_u32Number;
    u8 Loc_u8Index=HLCD_NUMBER_BUFFER_SIZE-1U;
    u8 Loc_u8IsNegative=0U;

    if(Cpy_enuLcd>=TOTAL_LCD)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if((seq[Cpy_enuLcd]!=Init_Done) ||(send_state[Cpy_enuLcd]!=idle)||(LCD_StringPtr[Cpy_enuLcd]!=NULL) || LCD_CustomState[Cpy_enuLcd]!=custom_idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        if(Cpy_s32Number<0)
        {
            Loc_u8IsNegative=1U;

            Loc_u32Number=0U-(u32)Cpy_s32Number;
        }
        else
        {
            Loc_u32Number=(u32)Cpy_s32Number;
        }

        LCD_NumberBuffer[Cpy_enuLcd][Loc_u8Index]='\0';

        do
        {
            Loc_u8Index--;

            LCD_NumberBuffer[Cpy_enuLcd][Loc_u8Index]=(char)((Loc_u32Number%HLCD_DECIMAL_BASE)+'0');

            Loc_u32Number/=HLCD_DECIMAL_BASE;

        }while(Loc_u32Number!=0U); // works with zero 

        if(Loc_u8IsNegative==1U)
        {
            Loc_u8Index--;
            LCD_NumberBuffer[Cpy_enuLcd][Loc_u8Index]='-';
        }

        Loc_enuStatus=HLCD_WriteString(Cpy_enuLcd,&LCD_NumberBuffer[Cpy_enuLcd][Loc_u8Index]);
    }

    return Loc_enuStatus;
}

error_t HLCD_SetCursor(Lcd_t Cpy_enuLcd,Lcd_rows_t Cpy_enuRow,Lcd_cols_t Cpy_enuCol)
{
    error_t Loc_enuStatus=OK;

    if(Cpy_enuLcd>=TOTAL_LCD)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if((seq[Cpy_enuLcd]!=Init_Done) ||(LCD_StringPtr[Cpy_enuLcd]!=NULL) || LCD_CustomState[Cpy_enuLcd]!=custom_idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        Loc_enuStatus=HLCD_WriteCommand(Cpy_enuLcd,(u8)(HLCD_DDRAM_ADDRESS+Cpy_enuRow+Cpy_enuCol));
    }

    return Loc_enuStatus;
}

error_t HLCD_CustomChar(Lcd_t Cpy_enuLcd,const u8 *Cpy_pu8Pattern,u8 Cpy_u8Address)
{
    error_t Loc_enuStatus=OK;

    if(Cpy_enuLcd>=TOTAL_LCD ||Cpy_u8Address>=HLCD_CUSTOM_CHAR_COUNT)
    {
        Loc_enuStatus=OUT_OF_RANGE;
    }
    else if(Cpy_pu8Pattern==NULL)
    {
        Loc_enuStatus=NULL_PTR;
    }
    else if(seq[Cpy_enuLcd]!=Init_Done ||send_state[Cpy_enuLcd]!=idle ||LCD_StringPtr[Cpy_enuLcd]!=NULL ||LCD_CustomState[Cpy_enuLcd]!=custom_idle)
    {
        Loc_enuStatus=IN_PROGRESS;
    }
    else
    {
        for(u8 i=0;i<HLCD_CUSTOM_CHAR_SIZE;i++)
        {
            LCD_CustomPattern[Cpy_enuLcd][i]=Cpy_pu8Pattern[i];
        }

        LCD_CustomAddress[Cpy_enuLcd]=Cpy_u8Address;
        LCD_CustomIndex[Cpy_enuLcd]=0U;
        LCD_CustomState[Cpy_enuLcd]=custom_set_address;
    }

    return Loc_enuStatus;
}















