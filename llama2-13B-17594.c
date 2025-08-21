//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_TASKS 10
#define MAX_DESCRIPTION_LEN 256
#define MAX_PRIORITY 10

typedef struct task_t {
    int pid;
    int prio;
    char description[MAX_DESCRIPTION_LEN];
    time_t due_time;
} task_t;

typedef struct schedule_t {
    task_t tasks[MAX_TASKS];
    int next_task;
} schedule_t;

void init_schedule(schedule_t *schedule) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        schedule->tasks[i].pid = -1;
        schedule->tasks[i].prio = 0;
        strcpy(schedule->tasks[i].description, "");
        schedule->tasks[i].due_time = 0;
    }
    schedule->next_task = 0;
}

void add_task(schedule_t *schedule, int prio, const char *description) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        if (schedule->tasks[i].pid == -1) {
            break;
        }
    }
    if (i == MAX_TASKS) {
        printf("Error: too many tasks\n");
        return;
    }
    schedule->tasks[i].pid = getpid();
    schedule->tasks[i].prio = prio;
    strcpy(schedule->tasks[i].description, description);
    schedule->tasks[i].due_time = time(NULL) + (prio * 10) + (rand() % 100);
    schedule->next_task = i + 1;
}

void run_schedule(schedule_t *schedule) {
    int i;
    for (i = 0; i < schedule->next_task; i++) {
        if (schedule->tasks[i].pid == getpid()) {
            break;
        }
    }
    if (i == schedule->next_task) {
        printf("Error: task not found\n");
        return;
    }
    printf("Task %d: %s due at %s\n", schedule->tasks[i].pid, schedule->tasks[i].description, ctime(&schedule->tasks[i].due_time));
    if (schedule->tasks[i].due_time <= time(NULL)) {
        printf("Task %d completed\n", schedule->tasks[i].pid);
        schedule->tasks[i].pid = -1;
    }
}

int main() {
    schedule_t schedule;
    init_schedule(&schedule);
    add_task(&schedule, 5, "Do laundry");
    add_task(&schedule, 3, "Buy groceries");
    add_task(&schedule, 2, "Take out the trash");
    run_schedule(&schedule);
    return 0;
}