//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: single-threaded
#include <stdio.h>
#include <time.h>

#define MAX_TASKS 5

typedef struct Task {
    char name[20];
    int priority;
    void (*function)(void);
} Task;

void task_a(void) {
    printf("Task A is running!\n");
}

void task_b(void) {
    printf("Task B is running!\n");
}

void task_c(void) {
    printf("Task C is running!\n");
}

void task_d(void) {
    printf("Task D is running!\n");
}

void task_e(void) {
    printf("Task E is running!\n");
}

void scheduler(Task tasks[]) {
    int i = 0;
    for (i = 0; i < MAX_TASKS && tasks[i].function; i++) {
        printf("Task %s is scheduled with priority %d\n", tasks[i].name, tasks[i].priority);
    }
}

int main() {
    Task tasks[MAX_TASKS] = {
        {"Task A", 1, task_a},
        {"Task B", 2, task_b},
        {"Task C", 3, task_c},
        {"Task D", 4, task_d},
        {"Task E", 5, task_e}
    };

    scheduler(tasks);

    return 0;
}