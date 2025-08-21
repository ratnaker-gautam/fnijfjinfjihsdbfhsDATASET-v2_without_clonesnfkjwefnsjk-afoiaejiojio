//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_TASKS 10
#define MAX_DELAY 3600 // 1 hour

struct task {
    char *name;
    int prio;
    int delay;
};

struct task tasks[MAX_TASKS];
int task_count = 0;

void add_task(char *name, int prio, int delay) {
    tasks[task_count].name = name;
    tasks[task_count].prio = prio;
    tasks[task_count].delay = delay;
    task_count++;
}

void run_tasks() {
    int i;
    for (i = 0; i < task_count; i++) {
        if (tasks[i].delay > 0) {
            tasks[i].delay--;
        } else {
            printf("%s is done\n", tasks[i].name);
        }
    }
}

int main() {
    srand(time(NULL));

    add_task("Task 1", 1, 300);
    add_task("Task 2", 2, 200);
    add_task("Task 3", 3, 100);
    add_task("Task 4", 4, 500);
    add_task("Task 5", 5, 400);

    while (1) {
        run_tasks();
        sleep(rand() % 100);
    }

    return 0;
}