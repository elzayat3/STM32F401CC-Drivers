#include "../lib/STD_TYPES.h"

#include "../include/MCAL/RCC/RCC_Int.h"

#include "../include/MCAL/GPIO/GPIO_Int.h"

#include "../include/MCAL/UART/UART_Int.h"

#include "../include/SCHED/SCHED_int.h"

#include "../include/MCAL/NVIC/NVIC_Int.h"


const Pin_cfg_t pincfg={
    .speed=Low_Speed,
    .alt=AF7,
    .port=PORTA,
    .pin=PIN10,
    .mode=Alternative_Func,
    .pull=NOPULL,
    .out=Push_Pull
};

const Pin_cfg_t pincfg2={
    .speed=Low_Speed,
    .alt=AF7,
    .port=PORTA,
    .pin=PIN9,
    .mode=Alternative_Func,
    .pull=NOPULL,
    .out=Push_Pull
};

u8 data='A';


void run(void)
{
    UART_SendByte(UART_1, 'A');
}


void fun2(void)
{
    UART_ReceiveByte(UART_1,&data);
}



TASK task={
    .TASK_PTR=run,
    .TASK_CyclicTime=1000,
    .TASK_FirstDalay=0
};



int main(void)
{

    volatile u32 x=0;
    if(RCC_AHB1_Control(RCC_GPIOA,ON)==OK)
        {
            x++;
        }

        if(RCC_APB2_Control(RCC_USART1,ON )==OK)
        {
            x++;
        }

        if(GPIO_enuPinInit(&pincfg)==OK)
        {
            x++;
        }

        if(GPIO_enuPinInit(&pincfg2)==OK)
        {
            x++;
        }

        if(UART_Init(UART_1)==OK)
        {
            x++;
        }
        if(UART_SetCallback(UART_1,UART_RX_INTERRUPT,fun2)==OK)
        {
            x++;
        }
        if(UART_InterruptEnable(UART_1,UART_RX_INTERRUPT)==OK)
        {
            x++;
        }
        MNVIC_TriggerSoftwareIRQ(IRQ_USART1);
        

        if(SCHED_Init()==OK)
        {
            x++;

        }
        if(SCHED_registerRunnable(&task)==OK)
        {
            x++;
        }

        SCHED_Start();



}

