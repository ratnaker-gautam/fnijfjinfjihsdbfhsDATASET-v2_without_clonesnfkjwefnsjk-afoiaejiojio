//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_TASKS 5 // Number of tasks to be scheduled
#define TASK_DELAY 2 // Delay between each task in seconds

struct task {
    char name[20];
    int id;
};

void *task_function(void *param) {
    struct task *task = (struct task *) param;
    printf("Task %d: %s\n", task->id, task->name);
    return NULL;
}

int main() {
    struct task tasks[NUM_TASKS] = {
        {"Task 1", 1},
        {"Task 2", 2},
        {"Task 3", 3},
        {"Task 4", 4},
        {"Task 5", 5}
    };

    pthread_t threads[NUM_TASKS];
    int rc;

    for (int i = 0; i < NUM_TASKS; i++) {
        rc = pthread_create(&threads[i], NULL, task_function, (void *)&tasks[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }

        printf("Task %d scheduled\n", tasks[i].id);
        sleep(TASK_DELAY);
    }

    for (int i = 0; i < NUM_TASKS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All tasks completed\n");
    return 0;
}