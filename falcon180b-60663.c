//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_TASKS 5

int task_count = 0;
int finished_tasks = 0;

pthread_mutex_t task_mutex = PTHREAD_MUTEX_INITIALIZER;

void *task(void *arg) {
    int task_id = *(int *) arg;

    pthread_mutex_lock(&task_mutex);
    printf("Task %d started\n", task_id);
    pthread_mutex_unlock(&task_mutex);

    // Simulate some work
    sleep(rand() % 3);

    pthread_mutex_lock(&task_mutex);
    printf("Task %d finished\n", task_id);
    finished_tasks++;
    pthread_mutex_unlock(&task_mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_TASKS];
    int task_ids[NUM_TASKS];

    srand(time(NULL));

    // Create tasks with random IDs
    for (int i = 0; i < NUM_TASKS; i++) {
        task_ids[i] = rand() % 100;
        pthread_create(&threads[i], NULL, task, &task_ids[i]);
    }

    // Wait for all tasks to finish
    while (finished_tasks < NUM_TASKS) {
        sleep(1);
    }

    printf("All tasks finished\n");

    return 0;
}