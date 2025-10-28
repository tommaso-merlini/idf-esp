#define IO_MUX_FUN_IE 9u
#define IO_MUX_MCU_WPU 8u
#define GPIO_FUNC_OUT_SEL 8u

#define IO_MUX_BASE_ADD 0x60009000UL
#define GPIO_BASE_ADD   0x60004000UL

/* dereference the pointers in the macros */
#define GPIO_IN_REG          (volatile uint32_t *)(GPIO_BASE_ADD + 0x3c)
#define GPIO_OUT_W1TS_REG    (volatile uint32_t *)(GPIO_BASE_ADD + 0x0008)
#define GPIO_OUT_W1TC_REG    (volatile uint32_t *)(GPIO_BASE_ADD + 0x000C)
#define GPIO_ENABLE_W1TS_REG (volatile uint32_t *)(GPIO_BASE_ADD + 0x0024)
#define GPIO_ENABLE_W1TC_REG (volatile uint32_t *)(GPIO_BASE_ADD + 0x0028)
