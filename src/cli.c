#include "cli.h"

#include "scheduler.h"
#include "task.h"
#include "uart.h"

#include <stdint.h>

static int str_eq(const char *a, const char *b) {
    while ((*a != '\0') && (*b != '\0')) {
        if (*a != *b) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0') && (*b == '\0');
}

static void cli_exec(const char *cmd) {
    uint32_t i;
    tcb_t *tasks;
    if (str_eq(cmd, "help")) {
        uart_puts("\nCommands: help, tick, ps\n");
    } else if (str_eq(cmd, "tick")) {
        uart_puts("\nTick=");
        uart_put_u32(scheduler_ticks());
        uart_puts("\n");
    } else if (str_eq(cmd, "ps")) {
        tasks = task_table();
        uart_puts("\nTasks:\n");
        for (i = 0u; i < task_count(); i++) {
            uart_puts(" - ");
            uart_puts(tasks[i].name);
            uart_puts(" run=");
            uart_put_u32(tasks[i].run_count);
            uart_puts(" state=");
            uart_puts(tasks[i].state == TASK_READY ? "READY" : "SLEEP");
            uart_puts("\n");
        }
    } else if (cmd[0] != '\0') {
        uart_puts("\nUnknown: ");
        uart_puts(cmd);
        uart_puts("\n");
    }
}

void cli_task(void *arg) {
    char line[48];
    uint32_t idx = 0u;
    int c;
    (void)arg;

    uart_puts("\nNamsson RTOS CLI ready. Type help\n> ");
    while (1) {
        c = uart_getc_nonblocking();
        if (c < 0) {
            task_delay(1u);
            continue;
        }
        if ((c == '\r') || (c == '\n')) {
            line[idx] = '\0';
            cli_exec(line);
            idx = 0u;
            uart_puts("> ");
            continue;
        }
        if ((c == 8) || (c == 127)) {
            if (idx > 0u) {
                idx--;
                uart_puts("\b \b");
            }
            continue;
        }
        if (idx < (sizeof(line) - 1u)) {
            line[idx++] = (char)c;
            uart_putc((char)c);
        }
    }
}
