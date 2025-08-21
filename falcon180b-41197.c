//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Function prototypes
void *task_scheduler(void *param);
void add_task(int priority, char *name);

// Global variables
int num_tasks = 0;
int max_priority = 0;
struct task {
    int priority;
    char name[50];
    int completed;
} tasks[100];

// Function to add a task to the scheduler
void add_task(int priority, char *name) {
    tasks[num_tasks].priority = priority;
    strcpy(tasks[num_tasks].name, name);
    tasks[num_tasks].completed = 0;
    num_tasks++;
    if (priority > max_priority) {
        max_priority = priority;
    }
}

// Function to run the task scheduler
void *task_scheduler(void *param) {
    int i, j;
    while (1) {
        for (i = 0; i < num_tasks; i++) {
            if (!tasks[i].completed) {
                for (j = i + 1; j < num_tasks; j++) {
                    if (tasks[j].priority > tasks[i].priority) {
                        break;
                    }
                }
                if (j == num_tasks) {
                    tasks[i].completed = 1;
                    printf("Task %s completed with priority %d\n", tasks[i].name, tasks[i].priority);
                }
            }
        }
    }
    return NULL;
}

int main() {
    int i;
    for (i = 0; i < 10; i++) {
        add_task(i, "Task");
    }
    for (i = 0; i < 5; i++) {
        add_task(i, "High Priority Task");
    }
    for (i = 0; i < 3; i++) {
        add_task(i, "Low Priority Task");
    }
    printf("Max priority: %d\n", max_priority);
    pthread_t threads[num_tasks];
    int rc;
    for (i = 0; i < num_tasks; i++) {
        rc = pthread_create(&threads[i], NULL, task_scheduler, NULL);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }
    for (i = 0; i < num_tasks; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}