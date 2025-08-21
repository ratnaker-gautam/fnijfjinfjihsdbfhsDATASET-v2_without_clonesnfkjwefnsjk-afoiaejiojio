//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void *thread_func(void *arg) {
    int n = *(int *) arg;
    int result = fibonacci(n);
    printf("Fibonacci(%d) = %d\n", n, result);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int nums[NUM_THREADS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    pthread_attr_t attr;
    int rc;

    rc = pthread_attr_init(&attr);
    if (rc!= 0) {
        printf("Error: unable to init attribute, %d\n", rc);
        exit(1);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], &attr, thread_func, (void *) &nums[i]);
        if (rc!= 0) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc!= 0) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(1);
        }
    }

    return 0;
}