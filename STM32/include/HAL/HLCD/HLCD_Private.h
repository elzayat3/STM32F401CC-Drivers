#ifndef HLCD_PRIVATE_H
#define HLCD_PRIVATE_H

typedef enum
{
    No_Req,
    Init_pins,
    power_on_wait,
    function_set,
    function_set_wait,
    displayOnOff,
    displayOnOff_wait,
    display_clear,
    display_clear_wait,
    EntryModeSet,
    Init_Done

}HLCD_InitSeq_t;

typedef enum
{
    HLCD_TX_EN_HIGH,
    HLCD_TX_EN_LOW,
    HLCD_TX_SECOND_NIBBLE,
    HLCD_TX_COMPLETE
} HLCD_TxStep_t;


typedef enum
{
    custom_idle,
    custom_set_address,
    custom_write_pattern,
    custom_restore_ddram,
    custom_done

} HLCD_CustomSeq_t;


#define MAX_DATA_PINS   8


#define HLCD_TASK_PERIOD_MS     2U
#define HLCD_POWER_ON_TIME_MS   32U

#define HLCD_POWER_ON_TICKS (HLCD_POWER_ON_TIME_MS / HLCD_TASK_PERIOD_MS)


#define HLCD_4BIT_START_NIBBLE    0x02U

#define HLCD_FUNCTION_SET_4BIT    0x28U
#define HLCD_FUNCTION_SET_8BIT    0x38U

#define HLCD_DISPLAY_ON          0x0CU
#define HLCD_DISPLAY_CLEAR       0x01U
#define HLCD_ENTRY_MODE          0x06U


#define HLCD_FUNCTION_FIRST_STEP  0U
#define HLCD_FUNCTION_LAST_STEP   1U


#define HLCD_FULL_BYTE           0U
#define HLCD_RAW_NIBBLE          1U

#define HLCD_NIBBLE_SHIFT  4U
#define HLCD_NIBBLE_MASK   0x0FU
#define HLCD_BIT_MASK      0x01U


#define HLCD_NUMBER_BUFFER_SIZE  12U
#define HLCD_DECIMAL_BASE        10U

#define HLCD_DDRAM_ADDRESS  0x80U


#define HLCD_CGRAM_ADDRESS       0x40U
#define HLCD_CUSTOM_CHAR_SIZE    8U
#define HLCD_CUSTOM_CHAR_COUNT   8U




#endif /* HLCD_PRIVATE */
