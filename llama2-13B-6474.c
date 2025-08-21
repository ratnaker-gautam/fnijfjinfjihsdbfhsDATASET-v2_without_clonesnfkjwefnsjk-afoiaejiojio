//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_DELAY 300

typedef struct task {
    char name[50];
    int delay;
    void (*function)(void);
} task_t;

typedef struct sched_struct {
    task_t tasks[MAX_TASKS];
    int head, tail;
} sched_t;

void init_sched(sched_t *sched) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        sched->tasks[i].name[0] = '\0';
        sched->tasks[i].delay = 0;
        sched->tasks[i].function = NULL;
    }

    sched->head = 0;
    sched->tail = -1;
}

void add_task(sched_t *sched, char *name, int delay, void (*function)(void)) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        if (sched->tasks[i].name[0] == '\0') {
            strcpy(sched->tasks[i].name, name);
            sched->tasks[i].delay = delay;
            sched->tasks[i].function = function;
            break;
        }
    }

    if (i == MAX_TASKS) {
        printf("Error: Unable to add task\n");
    }
}

void run_sched(sched_t *sched) {
    int i;

    for (i = sched->head; i != sched->tail; i = (i + 1) % MAX_TASKS) {
        if (sched->tasks[i].delay > 0) {
            sched->tasks[i].delay--;
        } else {
            sched->tasks[i].function();
            sched->tasks[i].delay = 0;
        }
    }
}

int main() {
    sched_t sched;

    init_sched(&sched);

    add_task(&sched, "Task 1", 100, printf("Task 1 executed\n"));
    add_task(&sched, "Task 2", 200, printf("Task 2 executed\n"));
    add_task(&sched, "Task 3", 300, printf("Task 3 executed\n"));

    while (1) {
        run_sched(&sched);
        sleep(1);
    }

    return 0;
}