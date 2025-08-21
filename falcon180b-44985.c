//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024*1024

typedef struct {
    int id;
    int priority;
    void *(*func)(void *);
    void *arg;
} thread_t;

void *thread_func(void *arg) {
    thread_t *thread = (thread_t *) arg;

    printf("Thread %d started with priority %d\n", thread->id, thread->priority);
    thread->func(thread->arg);
    printf("Thread %d finished\n", thread->id);

    return NULL;
}

int compare(const void *a, const void *b) {
    thread_t *thread_a = (thread_t *) a;
    thread_t *thread_b = (thread_t *) b;

    if (thread_a->priority > thread_b->priority) {
        return -1;
    } else if (thread_a->priority < thread_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_t threads_data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        threads_data[i].id = i + 1;
        threads_data[i].priority = rand() % 10 + 1;
        threads_data[i].func = &thread_func;
        threads_data[i].arg = &threads_data[i];
    }

    qsort(threads_data, NUM_THREADS, sizeof(thread_t), compare);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, threads_data[i].func, threads_data[i].arg);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}