//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sched.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 10
#define DELAY_FACTOR 2

typedef struct task_struct {
    int pid;
    int priority;
    char *name;
    int delay;
} task_t;

typedef struct sched_struct {
    task_t tasks[MAX_TASKS];
    int running_task;
    int next_task;
} sched_t;

void init_sched(sched_t *sched) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        sched->tasks[i].pid = -1;
        sched->tasks[i].priority = 0;
        sched->tasks[i].name = NULL;
        sched->tasks[i].delay = 0;
    }

    sched->running_task = -1;
    sched->next_task = 0;
}

void add_task(sched_t *sched, int priority, char *name, int delay) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        if (sched->tasks[i].pid == -1) {
            break;
        }
    }

    if (i == MAX_TASKS) {
        printf("Error: Maximum number of tasks reached\n");
        return;
    }

    sched->tasks[i].priority = priority;
    sched->tasks[i].name = name;
    sched->tasks[i].delay = delay;
    sched->tasks[i].pid = getpid();
}

void sched_run(sched_t *sched) {
    int running_task = sched->running_task;
    int next_task = sched->next_task;

    if (running_task != -1) {
        // Check if the current task is completed
        if (sched->tasks[running_task].delay == 0) {
            // Task is completed, move to the next task
            sched->running_task = next_task;
            sched->next_task = (next_task + 1) % MAX_TASKS;
        } else {
            // Task is still running, delay for the remaining time
            usleep(sched->tasks[running_task].delay * 1000000);
        }
    } else {
        // No running task, start the first task
        sched->running_task = next_task;
    }
}

void sched_cleanup(sched_t *sched) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        if (sched->tasks[i].pid != -1) {
            kill(sched->tasks[i].pid, SIGKILL);
        }
    }
}

int main() {
    sched_t sched;

    init_sched(&sched);

    add_task(&sched, 5, "Task 1", 10);
    add_task(&sched, 3, "Task 2", 5);
    add_task(&sched, 7, "Task 3", 20);

    while (1) {
        sched_run(&sched);
    }

    sched_cleanup(&sched);

    return 0;
}