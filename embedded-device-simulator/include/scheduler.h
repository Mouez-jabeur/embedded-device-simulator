#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

#define SCHEDULER_MAX_TASKS 16

typedef void (*TaskFn)(void);

typedef struct {
    const char *name;
    TaskFn      fn;
    uint32_t    period_ticks; /* run every N ticks */
    uint32_t    ticks_until_run;
    int         enabled;
} ScheduledTask;

void scheduler_init(void);

/* Register a periodic task. Returns task id, or -1 on failure. */
int scheduler_register_task(const char *name, TaskFn fn, uint32_t period_ticks);

void scheduler_enable_task(int task_id, int enabled);

/* Advance simulated time by one tick: runs any due tasks and
 * publishes EVENT_SCHEDULER_TICK. */
void scheduler_tick(void);

uint32_t scheduler_current_tick(void);

void scheduler_print_tasks(void);

#endif /* SCHEDULER_H */
