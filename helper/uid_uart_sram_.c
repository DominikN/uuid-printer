#include <stdint.h>

/* STM32F0 unique device ID */
#define UID_BASE             0x1FFFF7ACu

/* RCC */
#define RCC_BASE             0x40021000u
#define RCC_AHBENR           (*(volatile uint32_t *)(RCC_BASE + 0x14))
#define RCC_APB1ENR          (*(volatile uint32_t *)(RCC_BASE + 0x1C))
#define RCC_AHBENR_GPIOAEN   (1u << 17)
#define RCC_APB1ENR_USART2EN (1u << 17)

/* GPIOA */
#define GPIOA_BASE           0x48000000u
#define GPIOA_MODER          (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL           (*(volatile uint32_t *)(GPIOA_BASE + 0x20))

/* USART2 */
#define USART2_BASE          0x40004400u
#define USART2_CR1           (*(volatile uint32_t *)(USART2_BASE + 0x00))
#define USART2_BRR           (*(volatile uint32_t *)(USART2_BASE + 0x0C))
#define USART2_ISR           (*(volatile uint32_t *)(USART2_BASE + 0x1C))
#define USART2_TDR           (*(volatile uint32_t *)(USART2_BASE + 0x28))

#define USART_CR1_UE         (1u << 0)
#define USART_CR1_TE         (1u << 3)
#define USART_ISR_TXE        (1u << 7)
#define USART_ISR_TC         (1u << 6)

/* vector table at 0x20001800 */
__attribute__((section(".isr_vector")))
const void *vector_table[] = {
    (void *)0x20004000u,
    (void *)0x20001809u
};

static void delay(volatile uint32_t n)
{
    while (n--) {
        __asm__ volatile ("nop");
    }
}

static void uart2_init(void)
{
    RCC_AHBENR  |= RCC_AHBENR_GPIOAEN;
    RCC_APB1ENR |= RCC_APB1ENR_USART2EN;

    /* PA2, PA3 -> alternate function */
    GPIOA_MODER &= ~((3u << (2 * 2)) | (3u << (3 * 2)));
    GPIOA_MODER |=  ((2u << (2 * 2)) | (2u << (3 * 2)));

    /* AF1 on PA2/PA3 = USART2 */
    GPIOA_AFRL &= ~((0xFu << (4 * 2)) | (0xFu << (4 * 3)));
    GPIOA_AFRL |=  ((1u  << (4 * 2)) | (1u  << (4 * 3)));

    USART2_CR1 = 0;

    /* assumes 8 MHz clock */
    USART2_BRR = 139u;   /* 8 MHz / 57600 ≈ 139 */

    USART2_CR1 = USART_CR1_TE | USART_CR1_UE;
}

static void putc_(char c)
{
    while ((USART2_ISR & USART_ISR_TXE) == 0u) {
    }
    USART2_TDR = (uint32_t)(uint8_t)c;
    while ((USART2_ISR & USART_ISR_TC) == 0u) {
    }
}

static void puts_(const char *s)
{
    while (*s) {
        putc_(*s++);
    }
}

static char hex_digit(uint8_t v)
{
    v &= 0x0Fu;
    return (v < 10u) ? ('0' + v) : ('A' + (v - 10u));
}

static void put_hex32(uint32_t v)
{
    for (int i = 7; i >= 0; --i) {
        putc_(hex_digit((uint8_t)(v >> (i * 4))));
    }
}

void reset_handler(void)
{
    uart2_init();

    for (;;) {
        puts_("HELLO\r\n");
        delay(800000);
    }
}

// void reset_handler(void)
// {
//     const volatile uint32_t *uid = (const volatile uint32_t *)UID_BASE;

//     uart2_init();


//     for (;;) {
//     puts_("UID32:");

//     put_hex32(uid[0]);
//     putc_(' ');
//     put_hex32(uid[1]);
//     putc_(' ');
//     put_hex32(uid[2]);
//     puts_("\r\n");
// delay(800000);
//     }
// }