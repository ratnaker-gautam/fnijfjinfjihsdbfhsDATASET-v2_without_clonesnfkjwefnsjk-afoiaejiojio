//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define PRIORITY_MAX 10
#define PRIORITY_MIN 1

struct thread_data {
    int thread_id;
    int priority;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    int priority = data->priority;

    printf("Thread %d started with priority %d\n", thread_id, priority);
    sleep(1);
    printf("Thread %d finished with priority %d\n", thread_id, priority);

    return NULL;
}

int compare_priority(const void *a, const void *b) {
    struct thread_data *data_a = (struct thread_data *) a;
    struct thread_data *data_b = (struct thread_data *) b;

    if (data_a->priority > data_b->priority) {
        return -1;
    } else if (data_a->priority < data_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].priority = rand() % (PRIORITY_MAX - PRIORITY_MIN + 1) + PRIORITY_MIN;
    }

    qsort(data, NUM_THREADS, sizeof(struct thread_data), compare_priority);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}