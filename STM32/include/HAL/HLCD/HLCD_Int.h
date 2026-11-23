#ifndef HLCD_INT_H
#define HLCD_INT_H

#include "../../MCAL/GPIO/GPIO_Int.h"

#include "HLCD_Private.h"

#include "HLCD_Cfg.h"

typedef enum 
{
    _4_bit=4,
    _8_bit=8
}LCD_mode_t;


typedef struct 
{
    port_t Lcd_port;
    pin_t  Lcd_pin;
    
}LCD_Pin_t;


typedef struct 
{
    LCD_mode_t mode;
    LCD_Pin_t RS;
    LCD_Pin_t EN;
    LCD_Pin_t pins[MAX_DATA_PINS];
}LCD_Cfg_t;


typedef enum 
{
    idle,
    write_data,
    write_cmd,
    wait,
    done
}HLCD_DataSeq_t;

typedef enum 
{
    nobusy,
    busy
}LCD_Busy_t;

typedef enum 
{
    row0=0x00,
    row1=0x40

}Lcd_rows_t;

typedef enum MyEnum
{
    col0,
    col1,    
    col2,
    col3,
    col4,
    col5,
    col6,
    col7,
    col8,
    col9,
    col10,
    col11,
    col12,    
    col13,
    col14,
    col15
}Lcd_cols_t;


error_t HLCD_AysncInit(void);

error_t HLCD_Notify(PTF fun);

void HLCD_Runnable(void);


error_t HLCD_WriteChar(Lcd_t Cpy_enuLcd, u8 Cpy_u8Char);

error_t HLCD_WriteString(Lcd_t Cpy_enuLcd,const char *Cpy_pchString);

error_t HLCD_Clear(Lcd_t Cpy_enuLcd);

error_t HLCD_WriteNumber(Lcd_t Cpy_enuLcd, s32 Cpy_s32Number);

error_t HLCD_SetCursor(Lcd_t Cpy_enuLcd,Lcd_rows_t Cpy_enuRow,Lcd_cols_t Cpy_enuCol);

error_t HLCD_CustomChar(Lcd_t Cpy_enuLcd,const u8 *Cpy_pu8Pattern,u8 Cpy_u8Address);


#endif /* HLCD_INT */
