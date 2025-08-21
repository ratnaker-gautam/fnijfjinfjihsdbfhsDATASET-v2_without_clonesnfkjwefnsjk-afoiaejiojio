//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 20
#define TASK_DESC_LEN 50

typedef struct task {
    char name[TASK_NAME_LEN];
    char desc[TASK_DESC_LEN];
    int prio;
    int status;
} task_t;

typedef struct schedule {
    task_t tasks[MAX_TASKS];
    int head;
    int tail;
} schedule_t;

void init_schedule(schedule_t *schedule) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        schedule->tasks[i].prio = i % 2 ? 10 : 5;
        strcpy(schedule->tasks[i].name, "Task");
        strcpy(schedule->tasks[i].desc, "This is a task");
        schedule->tasks[i].status = 0;
    }
    schedule->head = 0;
    schedule->tail = 0;
}

void add_task(schedule_t *schedule, char *name, char *desc, int prio) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        if (schedule->tasks[i].status == 0) {
            strcpy(schedule->tasks[i].name, name);
            strcpy(schedule->tasks[i].desc, desc);
            schedule->tasks[i].prio = prio;
            schedule->head = (schedule->head + 1) % MAX_TASKS;
            return;
        }
    }
    printf("Error: Task queue full\n");
}

void run_schedule(schedule_t *schedule) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        if (schedule->tasks[i].status == 0) {
            schedule->tasks[i].status = 1;
            printf("Running task %s\n", schedule->tasks[i].name);
            // Simulate task execution here
            sleep(schedule->tasks[i].prio);
            printf("Task %s finished\n", schedule->tasks[i].name);
            schedule->tasks[i].status = 0;
        }
    }
}

int main() {
    schedule_t schedule;
    init_schedule(&schedule);

    char name1[] = "Task 1";
    char desc1[] = "This is a task";
    int prio1 = 5;
    add_task(&schedule, name1, desc1, prio1);

    char name2[] = "Task 2";
    char desc2[] = "This is another task";
    int prio2 = 10;
    add_task(&schedule, name2, desc2, prio2);

    run_schedule(&schedule);

    return 0;
}