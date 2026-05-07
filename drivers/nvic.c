#include "nvic.h"

#include <stdint.h>

#define SCB_ICSR (*(volatile uint32_t *)0xE000ED04u)
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20u)

void nvic_init(void) {
    SCB_SHPR3 |= (0xFFu << 16);
    SCB_SHPR3 |= (0xFEu << 24);
}

void nvic_trigger_pendsv(void) {
    SCB_ICSR = (1u << 28);
}
