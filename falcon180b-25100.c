//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_VALUE 1000000

int values[MAX_VALUE];
int count = 0;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int i = count;

    while (i < count + 100) {
        values[i] = fibonacci(i);
        i++;
    }

    pthread_exit(NULL);
}

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    } else {
        return fibonacci(n-1) + fibonacci(n-2);
    }
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_VALUE; i++) {
        printf("%d ", values[i]);
    }

    return 0;
}