#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

void scheduler_init(void);
void scheduler_tick(void);
void scheduler_start(void);
uint32_t scheduler_ticks(void);

void SVC_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);

#endif
