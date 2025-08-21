//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10

struct task {
    char name[20];
    int priority;
    int duration;
};

void *execute_task(void *param) {
    struct task *task = (struct task *) param;
    int i;

    printf("Executing task %s with priority %d and duration %d\n", task->name, task->priority, task->duration);

    for (i = 0; i < task->duration; i++) {
        printf(".");
        sleep(1);
    }

    printf("\n");
    pthread_exit(0);
}

int main() {
    int i, j;
    struct task tasks[MAX_TASKS];
    pthread_t threads[MAX_TASKS];

    srand(time(NULL));

    for (i = 0; i < MAX_TASKS; i++) {
        strcpy(tasks[i].name, "Task");
        tasks[i].priority = rand() % 10;
        tasks[i].duration = rand() % 5 + 1;
    }

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, execute_task, (void *) &tasks[i]);
    }

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}