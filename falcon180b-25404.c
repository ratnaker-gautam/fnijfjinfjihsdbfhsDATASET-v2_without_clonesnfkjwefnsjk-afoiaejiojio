//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 10000000
#define ARRAY_SIZE 1000000

double A[ARRAY_SIZE];
double B[ARRAY_SIZE];
double C[ARRAY_SIZE];

void init_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        A[i] = rand() % 100;
        B[i] = rand() % 100;
    }
}

void *thread_func(void *arg) {
    int thread_id = (int) arg;
    int start_index = thread_id * ARRAY_SIZE / NUM_THREADS;
    int end_index = (thread_id + 1) * ARRAY_SIZE / NUM_THREADS;

    for (int i = start_index; i < end_index; i++) {
        C[i] = A[i] + B[i];
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    init_array();

    pthread_t threads[NUM_THREADS];
    int rc;

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void *) i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    double sum = 0.0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += C[i];
    }

    printf("Sum: %lf\n", sum);

    return 0;
}