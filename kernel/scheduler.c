#include "scheduler.h"
#include "nvic.h"
#include "task.h"

static uint32_t g_tick_count;
extern tcb_t *g_current_tcb;
static void scheduler_start_first_task(void);

void scheduler_init(void) {
    g_tick_count = 0u;
    if (task_count() > 0u) {
        task_set_current(0u);
    }
}

void scheduler_start(void) {
    if (task_count() == 0u) {
        while (1) {
        }
    }
    scheduler_start_first_task();
}

void scheduler_tick(void) {
    g_tick_count++;
    task_wake_ready(g_tick_count);
    nvic_trigger_pendsv();
}

uint32_t scheduler_ticks(void) {
    return g_tick_count;
}

void SysTick_Handler(void) {
    scheduler_tick();
}

__attribute__((naked)) void SVC_Handler(void) {
    __asm volatile(
        "ldr r3, =g_current_tcb         \n"
        "ldr r0, [r3]                   \n"
        "ldr r1, [r0]                   \n"
        "ldmia r1!, {r4-r11}            \n"
        "msr psp, r1                    \n"
        "movs r0, #2                    \n"
        "msr CONTROL, r0                \n"
        "isb                            \n"
        "ldr lr, =0xFFFFFFFD            \n"
        "bx lr                          \n");
}

__attribute__((naked)) void PendSV_Handler(void) {
    __asm volatile(
        "mov r12, lr                     \n"
        "mrs r0, psp                    \n"
        "ldr r3, =g_current_tcb         \n"
        "ldr r2, [r3]                   \n"
        "cbz r2, pendsv_restore         \n"
        "stmdb r0!, {r4-r11}            \n"
        "str r0, [r2]                   \n"
        "pendsv_restore:                \n"
        "bl task_select_next            \n"
        "ldr r3, =g_current_tcb         \n"
        "ldr r2, [r3]                   \n"
        "ldr r1, [r2]                   \n"
        "ldmia r1!, {r4-r11}            \n"
        "msr psp, r1                    \n"
        "mov lr, r12                    \n"
        "bx lr                          \n");
}

__attribute__((naked)) static void scheduler_start_first_task(void) {
    __asm volatile("svc 0");
}
