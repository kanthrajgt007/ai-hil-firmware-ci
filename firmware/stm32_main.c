#include <stdint.h>

#define USART2_BASE   0x40004400U
#define USART2_SR     (*(volatile uint32_t *)(USART2_BASE + 0x00U))
#define USART2_DR     (*(volatile uint32_t *)(USART2_BASE + 0x04U))
#define USART2_CR1    (*(volatile uint32_t *)(USART2_BASE + 0x0CU))

#define USART_SR_RXNE (1U << 5)
#define USART_SR_TXE  (1U << 7)

#define USART_CR1_RE  (1U << 2)
#define USART_CR1_TE  (1U << 3)
#define USART_CR1_UE  (1U << 13)

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;

int main(void);
void Reset_Handler(void);
void Default_Handler(void);

static void uart_init(void) {
    /* Renode's stm32f4.repl routes USART2 directly without RCC/GPIO setup. */
    USART2_CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

static void uart_putc(char c) {
    while ((USART2_SR & USART_SR_TXE) == 0U) {}
    USART2_DR = (uint32_t)(uint8_t)c;
}

static void uart_puts(const char *s) {
    while (*s != '\0') {
        uart_putc(*s++);
    }
}

static char uart_getc(void) {
    while ((USART2_SR & USART_SR_RXNE) == 0U) {}
    return (char)(USART2_DR & 0xFFU);
}

static int str_eq(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (*a++ != *b++) {
            return 0;
        }
    }
    return (*a == '\0' && *b == '\0');
}

static void handle_cmd(const char *cmd) {
    if (str_eq(cmd, "PING")) {
        uart_puts("PONG\r\n");
    } else if (str_eq(cmd, "READ_SENSOR")) {
        uart_puts("{\"temp_c\": 36.4, \"voltage_v\": 3.31}\r\n");
    } else {
        uart_puts("ERR: Unknown command\r\n");
    }
}

void Default_Handler(void) {
    while (1) {}
}

void Reset_Handler(void) {
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {
        *dst++ = *src++;
    }
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0U;
    }

    main();
    while (1) {}
}

__attribute__((section(".isr_vector"), used))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,        /* Initial Stack Pointer */
    (uint32_t)Reset_Handler,   /* Reset Handler */
    (uint32_t)Default_Handler, /* NMI Handler */
    (uint32_t)Default_Handler  /* HardFault Handler */
};

int main(void) {
    char buf[64];
    int idx = 0;

    uart_init();
    uart_puts("BOOT: STM32F4 Ready\r\n");

    while (1) {
        char c = uart_getc();

        if (c == '\r' || c == '\n') {
            if (idx > 0) {
                uart_puts("\r\n");
                buf[idx] = '\0';
                handle_cmd(buf);
                idx = 0;
            }
        } else if (c >= 0x20 && c <= 0x7E && idx < (int)sizeof(buf) - 1) {
            uart_putc(c); /* Echo for interactive / TerminalTester UART */
            buf[idx++] = c;
        }
    }
}
