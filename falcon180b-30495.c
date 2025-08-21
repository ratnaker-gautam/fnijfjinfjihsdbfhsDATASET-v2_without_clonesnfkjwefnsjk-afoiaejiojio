//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: realistic
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 5

struct thread_data {
    int thread_id;
    int sum;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int id = data->thread_id;
    int sum = 0;

    // Simulate some work being done
    for (int i = 0; i < 100000; i++) {
        sum += i;
    }

    printf("Thread %d completed with sum %d\n", id, sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(0));

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        data[i].sum = 0;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}