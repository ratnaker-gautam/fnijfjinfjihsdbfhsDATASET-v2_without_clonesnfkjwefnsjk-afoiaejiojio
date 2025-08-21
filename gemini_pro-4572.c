//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#define NUM_TASKS 3
#define TASK_A "TASK_A"
#define TASK_B "TASK_B"
#define TASK_C "TASK_C"

typedef struct task_info {
    char *name;
    void (*func)(void *);
    void *args;
} task_info;

void *task_a(void *args) {
    // Do something for task A
    printf("Task A running...\n");
    sleep(1);
    return NULL;
}

void *task_b(void *args) {
    // Do something for task B
    printf("Task B running...\n");
    sleep(2);
    return NULL;
}

void *task_c(void *args) {
    // Do something for task C
    printf("Task C running...\n");
    sleep(3);
    return NULL;
}

int main() {
    // Initialize task scheduler
    task_info tasks[NUM_TASKS];
    tasks[0].name = TASK_A;
    tasks[0].func = task_a;
    tasks[0].args = NULL;
    tasks[1].name = TASK_B;
    tasks[1].func = task_b;
    tasks[1].args = NULL;
    tasks[2].name = TASK_C;
    tasks[2].func = task_c;
    tasks[2].args = NULL;

    // Start task scheduler
    int i, num_tasks = NUM_TASKS;
    while (num_tasks > 0) {
        for (i = 0; i < NUM_TASKS; i++) {
            if (tasks[i].name != NULL) {
                pthread_t tid;
                pthread_create(&tid, NULL, tasks[i].func, tasks[i].args);
                pthread_detach(tid);
                printf("Task %s started\n", tasks[i].name);
                tasks[i].name = NULL;
                num_tasks--;
            }
        }
        sleep(1);
    }

    // Wait for all tasks to finish
    while (num_tasks > 0) {
        sleep(1);
    }

    return 0;
}