//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_TASKS 5

struct Task {
    char name[20];
    int priority;
    void (*function)(void);
};

void task_a(void) {
    printf("Task A: Hello, world!\n");
}

void task_b(void) {
    printf("Task B: I'm second in line.\n");
}

void task_c(void) {
    printf("Task C: Counting down...\n");
}

void task_d(void) {
    printf("Task D: Sweet dreams!\n");
}

void task_e(void) {
    printf("Task E: The final one.\n");
}

int main() {
    struct Task tasks[NUM_TASKS] = {
        {"Task A", 1, task_a},
        {"Task B", 2, task_b},
        {"Task C", 3, task_c},
        {"Task D", 4, task_d},
        {"Task E", 5, task_e}
    };

    int current_task = 0;

    while (current_task < NUM_TASKS) {
        printf("Current task: %s\n", tasks[current_task].name);
        sleep(1);
        current_task++;
    }

    return 0;
}