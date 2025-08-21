//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 4096
#define PRIORITY_RANGE 10

struct thread_data {
    int id;
    int priority;
    pthread_t thread_id;
    void *(*func)(void *);
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    pthread_t current_thread = pthread_self();
    printf("Thread %d started with priority %d\n", data->id, data->priority);
    sleep(1);
    printf("Thread %d completed\n", data->id);
    return NULL;
}

int compare_priority(const void *a, const void *b) {
    struct thread_data *thread_a = (struct thread_data *) a;
    struct thread_data *thread_b = (struct thread_data *) b;
    return thread_a->priority - thread_b->priority;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].priority = i * PRIORITY_RANGE / (NUM_THREADS - 1);
        thread_data[i].thread_id = pthread_self();
        thread_data[i].func = thread_func;
    }

    qsort(thread_data, NUM_THREADS, sizeof(struct thread_data), compare_priority);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_data[i].func, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}