//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 10
#define STACK_SIZE 1024

struct thread_data {
    int thread_id;
    int priority;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    int priority = data->priority;

    printf("Thread %d with priority %d started.\n", thread_id, priority);
    sleep(2 - priority);
    printf("Thread %d with priority %d finished.\n", thread_id, priority);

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

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].priority = rand() % 10 + 1;

        printf("Creating thread %d with priority %d.\n", data[i].thread_id, data[i].priority);
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}