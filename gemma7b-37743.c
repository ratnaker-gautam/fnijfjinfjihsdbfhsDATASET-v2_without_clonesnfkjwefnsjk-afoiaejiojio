//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define TASK_NUM 5

struct Task {
    char name[20];
    int priority;
    void (*func)(void);
};

void task_A(void) {
    printf("I am task A\n");
    sleep(2);
}

void task_B(void) {
    printf("I am task B\n");
    sleep(3);
}

void task_C(void) {
    printf("I am task C\n");
    sleep(4);
}

void task_D(void) {
    printf("I am task D\n");
    sleep(5);
}

void task_E(void) {
    printf("I am task E\n");
    sleep(6);
}

int main() {
    struct Task tasks[TASK_NUM] = {
        {"Task A", 1, task_A},
        {"Task B", 2, task_B},
        {"Task C", 3, task_C},
        {"Task D", 4, task_D},
        {"Task E", 5, task_E}
    };

    int i = 0;
    for (i = 0; i < TASK_NUM; i++) {
        printf("Starting task %s with priority %d\n", tasks[i].name, tasks[i].priority);
        tasks[i].func();
    }

    return 0;
}