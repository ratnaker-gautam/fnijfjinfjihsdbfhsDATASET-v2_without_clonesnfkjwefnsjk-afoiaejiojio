//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define N 1000
#define THREADS 5

struct thread_data {
    int id;
    int start;
    int end;
    int completed;
};

void* thread_func(void* data) {
    struct thread_data* td = data;
    int i = td->start;
    for (; i < td->end; i++) {
        if (i % 10 == 0) {
            printf("Thread %d is running at %d\n", td->id, i);
        }
        if (i == td->end - 1) {
            printf("Thread %d is complete\n", td->id);
        }
    }
    td->completed = 1;
    pthread_exit(NULL);
}

int main(void) {
    int i;
    struct thread_data threads[THREADS];
    pthread_t threads_handles[THREADS];
    sem_t sem;

    sem_init(&sem, 0, THREADS);

    for (i = 0; i < THREADS; i++) {
        threads[i].id = i;
        threads[i].start = i * N / THREADS;
        threads[i].end = (i + 1) * N / THREADS;
        threads[i].completed = 0;

        pthread_create(&threads_handles[i], NULL, thread_func, &threads[i]);
    }

    for (i = 0; i < THREADS; i++) {
        pthread_join(threads_handles[i], NULL);
    }

    sem_destroy(&sem);

    return 0;
}