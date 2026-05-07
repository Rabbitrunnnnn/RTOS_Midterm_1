#include "rtos.h"

#include "nvic.h"
#include "scheduler.h"
#include "systick.h"
#include "uart.h"

void rtos_init(void) {
    uart_init();
    nvic_init();
    systick_init(16000u);
    scheduler_init();
}

void rtos_start(void) {
    scheduler_start();
}
