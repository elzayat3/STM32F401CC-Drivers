#ifndef UART_PRIVATE_H
#define UART_PRIVATE_H

#define UART1_BASE_ADRESS (0x40011000)
#define UART2_BASE_ADRESS (0x40004400)
#define UART6_BASE_ADRESS (0x40011400)

#include "../../../lib/STD_TYPES.h"



typedef struct
{
    u32 SBK      :1;
    u32 RWU      :1;
    u32 RE       :1;
    u32 TE       :1;
    u32 IDLEIE   :1;
    u32 RXNEIE   :1;
    u32 TCIE     :1;
    u32 TXEIE    :1;
    u32 PEIE     :1;
    u32 PS       :1;
    u32 PCE      :1;
    u32 WAKE     :1;
    u32 M        :1;
    u32 UE       :1;
    u32 Reserved :1;
    u32 OVER8    :1;
    u32 Resrved2 :16;
}UART_CR1;



typedef struct
{
    u32 SR;
    u32 DR;
    u32 BRR;
    UART_CR1 CR1;
    u32 CR2;
    u32 CR3;
    u32 GTPR;
}UART_t;


#define UART1  ((volatile UART_t*)UART1_BASE_ADRESS)

#define UART2  ((volatile UART_t*)UART2_BASE_ADRESS)

#define UART6  ((volatile UART_t*)UART6_BASE_ADRESS)

#define ACTIVE    1

#define STOPBITS_MASK   0X03

#define STOPBITS_SHIFT   12

#define UART_SCALE              100000

#define UART_OVERSAMPLE_BASE    8

#define UART_OVERSAMPLE_FACTOR  2

#define UART_ROUNDING_DIV       2

#define UART_MANTISSA_MAX       0xFFF

#define UART_MANTISSA_SHIFT     4


#define UART_TX_BUFFER_SIZE     64

#define UART_RX_BUFFER_SIZE     64

#define UART_DATA_MASK          0xFF
#define UART_RX_ERROR_MASK      0x0F

#define TC   6

#define ORE  3

#define TXE  7

#define RXNE 5

#define LBD      8U
#define LBDIE    6U
//#define LBDL     5U
//#define LINEN    14U

#define UART_SR_RC_W0_MASK    0x360UL

#define DMAT    7U
#define DMAR    6U



#endif /* UART_PRIVATE */
