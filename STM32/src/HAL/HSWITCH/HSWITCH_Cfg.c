

#include "../../../Include/MCAL/GPIO/GPIO_Int.h"


#include "../../../Include/HAL/HSWITCH/HSWITCH_Cfg.h"

#include "../../../Include/HAL/HSWITCH/HSWITCH_Int.h"


switch_cfg_t SWITCH_CFG[TOTAL_SWITCHS]={
    [SW1]={
        .swicth_port=PORTB,
        .switch_pin=PIN1,
        .switch_pull=PULLUP,
        .pressed_state=PIN_Low,
        .state=undefine,
        .prev_state=undefine,
        .count=0

    },

    [SW2]={
        .swicth_port=PORTB,
        .switch_pin=PIN2,
        .switch_pull=PULLUP,
        .pressed_state=PIN_Low,
        .state=undefine,
        .prev_state=undefine,
        .count=0
    }
};