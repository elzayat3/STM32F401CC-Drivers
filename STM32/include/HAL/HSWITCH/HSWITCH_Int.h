#ifndef HSWITCH_INT_H
#define HSWITCH_INT_H


#include "../../MCAL/GPIO/GPIO_Int.h"

#include "HSWITCH_Cfg.h"



typedef enum
{
    release=0,
    pressed,
    prepressed,
    prerelease,
    undefine
}switch_state_t;


typedef struct 
{
    port_t swicth_port;
    pin_t  switch_pin;
    pull_t switch_pull;
    value_t pressed_state;
    switch_state_t state;
    switch_state_t prev_state;
    u8 count;
}switch_cfg_t;


error_t HSWITCH_Init(void);

error_t HSWITCH_ReadState(Switch_t Cpy_enuSwitch,switch_state_t*ref_enuState);


#endif /* HSWITCH_INT */
