//Falcon2-11B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define MAX_THREADS 4

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void* fibonacci_thread(void* args) {
    int thread_id = *((int*)args);
    int num = 0;
    int n = thread_id + 1;

    printf("Thread %d calculating Fibonacci number %d\n", thread_id, n);

    for (int i = 0; i < n; i++) {
        num = fibonacci(i);
        printf("Thread %d: Fibonacci number %d is %d\n", thread_id, i, num);
    }

    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    int thread_ids[num_threads];
    int i, j;

    for (i = 0; i < num_threads; i++) {
        thread_ids[i] = i + 1;
    }

    pthread_t threads[num_threads];
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], &attr, fibonacci_thread, (void*)&thread_ids[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}