//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_FIB_INDEX 40

typedef struct {
    int index;
    long long result;
} FibonacciTask;

FibonacciTask tasks[MAX_FIB_INDEX + 1];
pthread_mutex_t mutex;

long long fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void* calculate_fibonacci(void* arg) {
    FibonacciTask* task = (FibonacciTask*)arg;
    int n = task->index;

    long long result = fibonacci(n);

    pthread_mutex_lock(&mutex);
    task->result = result;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    // Prepare tasks
    for (int i = 0; i <= MAX_FIB_INDEX; i++) {
        tasks[i].index = i;
        tasks[i].result = 0;  // Initialize results
    }

    int tasks_per_thread = (MAX_FIB_INDEX + 1) / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        int start_index = i * tasks_per_thread;
        int end_index = (i == NUM_THREADS - 1) ? MAX_FIB_INDEX : start_index + tasks_per_thread;

        for (int j = start_index; j < end_index; j++) {
            pthread_create(&threads[j % NUM_THREADS], NULL, calculate_fibonacci, (void*)&tasks[j]);
        }

        for (int j = start_index; j < end_index; j++) {
            pthread_join(threads[j % NUM_THREADS], NULL);
        }
    }

    // Print the results
    printf("Fibonacci sequence:\n");
    for (int i = 0; i <= MAX_FIB_INDEX; i++) {
        printf("Fibonacci(%d) = %lld\n", tasks[i].index, tasks[i].result);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}