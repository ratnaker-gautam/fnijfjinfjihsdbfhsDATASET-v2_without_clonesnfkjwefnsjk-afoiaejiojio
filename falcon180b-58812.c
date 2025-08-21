//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_TASKS 5

struct task {
    int id;
    void (*function)(void);
};

void task1(void) {
    printf("Task 1 executed.\n");
}

void task2(void) {
    printf("Task 2 executed.\n");
}

void task3(void) {
    printf("Task 3 executed.\n");
}

void task4(void) {
    printf("Task 4 executed.\n");
}

void task5(void) {
    printf("Task 5 executed.\n");
}

void* run_task(void* arg) {
    struct task* task = (struct task*) arg;
    task->function();
    return NULL;
}

int main() {
    pthread_t threads[NUM_TASKS];
    struct task tasks[NUM_TASKS] = {
        {1, task1},
        {2, task2},
        {3, task3},
        {4, task4},
        {5, task5}
    };

    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_create(&threads[i], NULL, run_task, &tasks[i]);
    }

    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}