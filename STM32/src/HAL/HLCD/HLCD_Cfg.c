

#include "../../../Include/MCAL/GPIO/GPIO_Int.h"

#include "../../../Include/HAL/HLCD/HLCD_Cfg.h"

#include "../../../Include/HAL/HLCD/HLCD_Int.h"



const LCD_Cfg_t LCD_Cfg[TOTAL_LCD]={

    [LCD1]={
        .mode=_4_bit,
        .RS={
            .Lcd_port=PORTA,
            .Lcd_pin=PIN0
        },
        .EN={
            .Lcd_port=PORTA,
            .Lcd_pin=PIN1
        },
        .pins={

            [0]={
                .Lcd_port=PORTA,
                .Lcd_pin=PIN2,
            },
            [1]={
                .Lcd_port=PORTA,
                .Lcd_pin=PIN3,
            },
            [2]={
                .Lcd_port=PORTA,
                .Lcd_pin=PIN4,
            },
            [3]={
                .Lcd_port=PORTA,
                .Lcd_pin=PIN5,
            }
        }

    }

};