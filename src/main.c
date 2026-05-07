#include "rtos.h"
#include "cli.h"
#include "scheduler.h"
#include "task.h"
#include "uart.h"

#include <stdint.h>

static void idle_task(void *arg) {
    (void)arg;
    while (1) {
        __asm volatile("wfi");
    }
}

static void heartbeat_task(void *arg) {
    (void)arg;
    while (1) {
        task_delay(1000u);
        uart_puts("[bg] heartbeat tick=");
        uart_put_u32(scheduler_ticks());
        uart_puts("\n");
    }
}

int main(void) {
    task_create(cli_task, 0, "cli");
    task_create(heartbeat_task, 0, "heartbeat");
    task_create(idle_task, 0, "idle");

    rtos_init();
    uart_puts("\nBoot OK: starting scheduler...\n");
    rtos_start();

    while (1) {
    }

    return 0;
}