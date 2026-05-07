#include "task.h"
#include "nvic.h"
#include "scheduler.h"

static tcb_t g_tasks[TASK_MAX_COUNT];
static uint32_t g_task_count;
static uint32_t g_current_idx;
tcb_t *g_current_tcb;
static void task_stack_init(tcb_t *tcb, task_entry_t entry, void *arg) {
    uint32_t *sp = &tcb->stack[TASK_STACK_WORDS];

    *(--sp) = 0x01000000u;
    *(--sp) = (uint32_t)entry;
    *(--sp) = 0xFFFFFFFDu;
    *(--sp) = 0x12121212u;
    *(--sp) = 0x03030303u;
    *(--sp) = 0x02020202u;
    *(--sp) = 0x01010101u;
    *(--sp) = (uint32_t)arg;

    *(--sp) = 0x11111111u;
    *(--sp) = 0x10101010u;
    *(--sp) = 0x09090909u;
    *(--sp) = 0x08080808u;
    *(--sp) = 0x07070707u;
    *(--sp) = 0x06060606u;
    *(--sp) = 0x05050505u;
    *(--sp) = 0x04040404u;

    tcb->sp = sp;
}

int task_create(task_entry_t entry, void *arg, const char *name) {
    tcb_t *tcb;
    if (g_task_count >= TASK_MAX_COUNT) {
        return -1;
    }

    tcb = &g_tasks[g_task_count];
    tcb->name = name;
    tcb->run_count = 0u;
    tcb->wake_tick = 0u;
    tcb->state = TASK_READY;
    task_stack_init(tcb, entry, arg);
    g_task_count++;
    return 0;
}

void task_set_current(uint32_t idx) {
    g_current_idx = idx;
    g_current_tcb = &g_tasks[g_current_idx];
}

tcb_t *task_current(void) {
    return g_current_tcb;
}

tcb_t *task_table(void) {
    return g_tasks;
}

uint32_t task_count(void) {
    return g_task_count;
}

uint32_t task_current_index(void) {
    return g_current_idx;
}

void task_select_next(void) {
    uint32_t next = g_current_idx;
    uint32_t i;
    for (i = 0u; i < g_task_count; i++) {
        next = (next + 1u) % g_task_count;
        if (g_tasks[next].state == TASK_READY) {
            task_set_current(next);
            g_current_tcb->run_count++;
            return;
        }
    }
}

void task_delay(uint32_t ticks) {
    uint32_t now;
    if ((g_current_tcb == 0) || (ticks == 0u)) {
        return;
    }

    now = scheduler_ticks();
    g_current_tcb->wake_tick = now + ticks;
    g_current_tcb->state = TASK_SLEEP;
    nvic_trigger_pendsv();
}

void task_wake_ready(uint32_t now_tick) {
    uint32_t i;
    for (i = 0u; i < g_task_count; i++) {
        if ((g_tasks[i].state == TASK_SLEEP) && ((int32_t)(now_tick - g_tasks[i].wake_tick) >= 0)) {
            g_tasks[i].state = TASK_READY;
        }
    }
}