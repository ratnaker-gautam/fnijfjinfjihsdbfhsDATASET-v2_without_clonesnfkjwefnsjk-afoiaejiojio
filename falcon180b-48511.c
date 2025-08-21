//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define STACK_SIZE 1024

struct thread_data {
    int thread_id;
    int priority;
    int quantum;
};

void *thread_function(void *param) {
    struct thread_data *data = (struct thread_data *) param;
    int thread_id = data->thread_id;
    int priority = data->priority;
    int quantum = data->quantum;

    printf("Thread %d started with priority %d and quantum %d\n", thread_id, priority, quantum);

    for (int i = 0; i < 10; i++) {
        printf("Thread %d is running...\n", thread_id);
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        data[i].priority = rand() % 10;
        data[i].quantum = rand() % 5 + 1;

        printf("Creating thread %d with priority %d and quantum %d\n", i, data[i].priority, data[i].quantum);

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}