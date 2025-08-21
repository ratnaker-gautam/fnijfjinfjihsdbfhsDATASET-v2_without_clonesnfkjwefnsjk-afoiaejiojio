//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_DELAY 10000

struct task {
    char *name;
    void (*function)(void);
    int delay;
};

static struct task tasks[MAX_TASKS];
static int task_count = 0;

void add_task(char *name, void (*function)(void), int delay) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Maximum number of tasks exceeded\n");
        return;
    }

    tasks[task_count].name = name;
    tasks[task_count].function = function;
    tasks[task_count].delay = delay;
    task_count++;
}

void schedule_tasks(void) {
    int i;
    for (i = 0; i < task_count; i++) {
        if (tasks[i].delay > 0) {
            sleep(tasks[i].delay);
        }
        tasks[i].function();
    }
}

int main(void) {
    char *task_names[] = {"Task 1", "Task 2", "Task 3"};
    void (*task_functions[])(void) = {
        (void(*)())printf("Task 1\n"),
        (void(*)())printf("Task 2\n"),
        (void(*)())printf("Task 3\n")
    };
    int task_delays[] = {1000, 5000, 10000};

    for (int i = 0; i < sizeof(task_names) / sizeof(char *); i++) {
        add_task(task_names[i], task_functions[i], task_delays[i]);
    }

    while (1) {
        schedule_tasks();
    }

    return 0;
}