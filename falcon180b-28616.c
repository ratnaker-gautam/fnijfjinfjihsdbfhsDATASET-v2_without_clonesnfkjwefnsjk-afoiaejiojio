//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024*1024

typedef struct {
    int id;
    int priority;
    int period;
    int quantum;
} task_t;

void *run_task(void *param) {
    task_t *task = (task_t *) param;
    int i, j;

    for (i = 0; i < task->period; i++) {
        for (j = 0; j < task->quantum; j++) {
            printf("Task %d running with priority %d\n", task->id, task->priority);
            sleep(1);
        }
        printf("Task %d completed\n", task->id);
        sleep(task->period - task->quantum);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    task_t tasks[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        tasks[i].id = i + 1;
        tasks[i].priority = i + 1;
        tasks[i].period = 10 - i;
        tasks[i].quantum = 3;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, run_task, &tasks[i]);
        printf("Task %d created\n", tasks[i].id);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Task %d terminated\n", tasks[i].id);
    }

    return 0;
}