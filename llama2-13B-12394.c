//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_SIZE 100
#define SCHEDULE_SIZE 1000

typedef struct {
    char name[20];
    int prio;
    int duration;
    int start_time;
    int end_time;
} task_t;

typedef struct {
    task_t tasks[MAX_TASKS];
    int head;
    int tail;
} schedule_t;

void init_schedule(schedule_t *schedule) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        schedule->tasks[i].prio = i % 2 ? 10 : 20;
        schedule->tasks[i].duration = 50 + (i % 2) * 20;
        schedule->tasks[i].start_time = 0;
        schedule->tasks[i].end_time = schedule->tasks[i].duration;
    }

    schedule->head = 0;
    schedule->tail = 0;
}

void add_task(schedule_t *schedule, char *name, int prio, int duration) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        if (schedule->tasks[i].prio > prio) {
            break;
        }
    }

    if (i == MAX_TASKS) {
        printf("Error: No more space in the schedule\n");
        return;
    }

    strcpy(schedule->tasks[i].name, name);
    schedule->tasks[i].prio = prio;
    schedule->tasks[i].duration = duration;
    schedule->tasks[i].start_time = 0;
    schedule->tasks[i].end_time = duration;

    if (schedule->head == 0) {
        schedule->head = i;
    }

    if (schedule->tail == 0) {
        schedule->tail = i;
    }
}

void run_schedule(schedule_t *schedule) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        if (schedule->tasks[i].start_time == 0) {
            continue;
        }

        if (schedule->tasks[i].end_time > 0) {
            schedule->tasks[i].end_time -= get_time();
            if (schedule->tasks[i].end_time <= 0) {
                schedule->tasks[i].end_time = 0;
            }
        }

        if (schedule->tasks[i].end_time == 0) {
            schedule->tasks[i].start_time = 0;
        }
    }
}

int get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec;
}

int main() {
    schedule_t schedule;

    init_schedule(&schedule);

    add_task(&schedule, "Task 1", 10, 100);
    add_task(&schedule, "Task 2", 20, 200);
    add_task(&schedule, "Task 3", 10, 300);

    run_schedule(&schedule);

    return 0;
}