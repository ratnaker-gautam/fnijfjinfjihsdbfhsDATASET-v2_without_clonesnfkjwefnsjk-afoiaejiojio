//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_TASKS 10
#define MAX_PRIORITY 10

typedef struct {
    int id;
    int priority;
    int task_num;
} thread_data_t;

sem_t mutex;
sem_t task_sem;

void initialize() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_TASKS; i++) {
        printf("Task %d has been assigned\n", i);
    }

    sem_init(&mutex, 0, 1);
    sem_init(&task_sem, 0, 0);
}

void *thread_func(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;
    int i;

    for (i = 0; i < thread_data->task_num; i++) {
        printf("Thread %d is working on task %d\n", thread_data->id, i);
        sleep(rand() % 3);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int i, j;

    initialize();

    for (i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].priority = rand() % MAX_PRIORITY;
        thread_data[i].task_num = rand() % NUM_TASKS;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}