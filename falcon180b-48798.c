//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5

struct thread_data {
    int id;
    int priority;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int count = 0;

    while (1) {
        printf("Thread %d with priority %d is running...\n", data->id, data->priority);
        count++;

        if (count == 10) {
            break;
        }

        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].priority = rand() % 10 + 1;

        printf("Thread %d with priority %d created.\n", data[i].id, data[i].priority);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}