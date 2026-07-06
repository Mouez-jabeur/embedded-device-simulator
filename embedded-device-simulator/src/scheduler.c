#include "scheduler.h"
#include "event_manager.h"
#include <stdio.h>
#include <string.h>

static ScheduledTask s_tasks[SCHEDULER_MAX_TASKS];
static int      s_task_count = 0;
static uint32_t s_tick = 0;

void scheduler_init(void) {
    s_task_count = 0;
    s_tick = 0;
    memset(s_tasks, 0, sizeof(s_tasks));
}

int scheduler_register_task(const char *name, TaskFn fn, uint32_t period_ticks) {
    if (s_task_count >= SCHEDULER_MAX_TASKS || fn == NULL || period_ticks == 0) {
        return -1;
    }
    ScheduledTask *t = &s_tasks[s_task_count];
    t->name = name;
    t->fn = fn;
    t->period_ticks = period_ticks;
    t->ticks_until_run = period_ticks;
    t->enabled = 1;
    return s_task_count++;
}

void scheduler_enable_task(int task_id, int enabled) {
    if (task_id < 0 || task_id >= s_task_count) return;
    s_tasks[task_id].enabled = enabled;
}

void scheduler_tick(void) {
    s_tick++;

    for (int i = 0; i < s_task_count; i++) {
        ScheduledTask *t = &s_tasks[i];
        if (!t->enabled) continue;

        if (t->ticks_until_run == 0) {
            t->fn();
            t->ticks_until_run = t->period_ticks;
        }
        t->ticks_until_run--;
    }

    event_manager_publish(EVENT_SCHEDULER_TICK, &s_tick, sizeof(s_tick));
}

uint32_t scheduler_current_tick(void) {
    return s_tick;
}

void scheduler_print_tasks(void) {
    printf("  %-20s %-10s %-12s\n", "TASK", "PERIOD", "STATUS");
    for (int i = 0; i < s_task_count; i++) {
        ScheduledTask *t = &s_tasks[i];
        printf("  %-20s %-10u %-12s\n", t->name, t->period_ticks,
               t->enabled ? "enabled" : "disabled");
    }
}
