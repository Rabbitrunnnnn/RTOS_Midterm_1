#ifndef TASK_H
#define TASK_H

#include <stdint.h>

#define TASK_MAX_COUNT 6u
#define TASK_STACK_WORDS 256u

typedef void (*task_entry_t)(void *arg);

typedef enum {
    TASK_READY = 0,
    TASK_SLEEP = 1
} task_state_t;

typedef struct {
    uint32_t *sp;
    uint32_t stack[TASK_STACK_WORDS];
    const char *name;
    uint32_t run_count;
    uint32_t wake_tick;
    task_state_t state;
} tcb_t;

int task_create(task_entry_t entry, void *arg, const char *name);
void task_set_current(uint32_t idx);
tcb_t *task_current(void);
tcb_t *task_table(void);
uint32_t task_count(void);
uint32_t task_current_index(void);
void task_select_next(void);
void task_delay(uint32_t ticks);
void task_wake_ready(uint32_t now_tick);

#endif
