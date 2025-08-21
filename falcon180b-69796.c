//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024

struct thread_data {
    int tid;
    int priority;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i, j;

    for (i = 0; i < 10; i++) {
        printf("Thread %d executing with priority %d\n", data->tid, data->priority);
        for (j = 0; j < 1000000; j++) {
            // Do some work
        }
    }

    return NULL;
}

int compare_priorities(const void *a, const void *b) {
    struct thread_data *data1 = (struct thread_data *) a;
    struct thread_data *data2 = (struct thread_data *) b;

    if (data1->priority > data2->priority) {
        return -1;
    } else if (data1->priority < data2->priority) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i;

    // Initialize thread data
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].tid = i + 1;
        data[i].priority = i % 5;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    // Sort threads by priority
    qsort(threads, NUM_THREADS, sizeof(pthread_t), compare_priorities);

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}