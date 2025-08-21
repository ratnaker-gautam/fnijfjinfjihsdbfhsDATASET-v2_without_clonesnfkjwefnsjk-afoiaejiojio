//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SIZE 100000000
#define MAX_THREADS 8

double A[SIZE];
double B[SIZE];
double C[SIZE];

void init_arrays() {
    for (int i = 0; i < SIZE; i++) {
        A[i] = 1.0;
        B[i] = 2.0;
    }
}

void *matrix_multiply(void *arg) {
    int thread_id = *(int *) arg;
    int start_row = thread_id * SIZE / MAX_THREADS;
    int end_row = (thread_id + 1) * SIZE / MAX_THREADS - 1;

    for (int i = start_row; i <= end_row; i++) {
        for (int j = 0; j < SIZE; j++) {
            C[i * SIZE + j] += A[i * SIZE + j] * B[j];
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    init_arrays();

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, matrix_multiply, &thread_ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    double result = 0.0;
    for (int i = 0; i < SIZE; i++) {
        result += C[i];
    }

    printf("Result: %lf\n", result);

    return 0;
}