#include <stdint.h>

/* RCC (STM32F4 style) */
#define RCC_BASE              0x40023800u
#define RCC_AHB1ENR           (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB2ENR           (*(volatile uint32_t *)(RCC_BASE + 0x44))
#define RCC_AHB1ENR_GPIOAEN   (1u << 0)
#define RCC_APB2ENR_USART1EN  (1u << 4)

/* GPIOA */
#define GPIOA_BASE            0x40020000u
#define GPIOA_MODER           (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRH            (*(volatile uint32_t *)(GPIOA_BASE + 0x24))

/* USART1 (STM32F4 style register layout) */
#define USART1_BASE           0x40011000u
#define USART1_SR             (*(volatile uint32_t *)(USART1_BASE + 0x00))
#define USART1_DR             (*(volatile uint32_t *)(USART1_BASE + 0x04))
#define USART1_BRR            (*(volatile uint32_t *)(USART1_BASE + 0x08))
#define USART1_CR1            (*(volatile uint32_t *)(USART1_BASE + 0x0C))

#define USART_CR1_UE          (1u << 13)
#define USART_CR1_TE          (1u << 3)
#define USART_SR_TXE          (1u << 7)
#define USART_SR_TC           (1u << 6)

/*
 * Pick a safe RAM address for your exact STM32F4.
 * 0x20002000 works on common F4 parts with >=64 KiB SRAM.
 */
void reset_handler(void);

__attribute__((section(".isr_vector")))
const void *vector_table[] = {
    (void *)0x20010000u,   /* initial MSP */
    (void *)reset_handler  /* reset */
};

static void delay(volatile uint32_t n)
{
    while (n--) {
        __asm__ volatile ("nop");
    }
}

static void uart1_init(void)
{
    /* Enable GPIOA and USART1 clocks */
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC_APB2ENR |= RCC_APB2ENR_USART1EN;

    /* PA9, PA10 -> alternate function */
    GPIOA_MODER &= ~((3u << (9 * 2)) | (3u << (10 * 2)));
    GPIOA_MODER |=  ((2u << (9 * 2)) | (2u << (10 * 2)));

    /* PA9/PA10 -> AF7 = USART1 */
    GPIOA_AFRH &= ~((0xFu << ((9 - 8) * 4)) | (0xFu << ((10 - 8) * 4)));
    GPIOA_AFRH |=  ((7u   << ((9 - 8) * 4)) | (7u   << ((10 - 8) * 4)));

    USART1_CR1 = 0;

    /*
     * Assumes USART kernel clock = 16 MHz (HSI on many STM32F4 reset states).
     * 16,000,000 / 57,600 ≈ 278
     */
    USART1_BRR = 278u;

    USART1_CR1 = USART_CR1_TE | USART_CR1_UE;
}

static void putc_(char c)
{
    while ((USART1_SR & USART_SR_TXE) == 0u) {
    }
    USART1_DR = (uint32_t)(uint8_t)c;
    while ((USART1_SR & USART_SR_TC) == 0u) {
    }
}

static void puts_(const char *s)
{
    while (*s) {
        putc_(*s++);
    }
}

void reset_handler(void)
{
    uart1_init();

    for (;;) {
        puts_("HELLO\r\n");
        delay(800000);
    }
}