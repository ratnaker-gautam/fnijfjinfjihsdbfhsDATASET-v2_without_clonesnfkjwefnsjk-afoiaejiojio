//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MATRIX_SIZE 512
#define NUM_THREADS 4

float matrixA[MATRIX_SIZE][MATRIX_SIZE];
float matrixB[MATRIX_SIZE][MATRIX_SIZE];
float resultMatrix[MATRIX_SIZE][MATRIX_SIZE];

typedef struct {
    int thread_id;
    int num_threads;
} ThreadData;

void *multiply_matrices(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int tid = data->thread_id;
    int num_threads = data->num_threads;

    int rows_per_thread = MATRIX_SIZE / num_threads;
    int start_row = tid * rows_per_thread;
    int end_row = (tid + 1) * rows_per_thread;

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            resultMatrix[i][j] = 0.0f;
            for (int k = 0; k < MATRIX_SIZE; k++) {
                resultMatrix[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
    return NULL;
}

void initialize_matrices() {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrixA[i][j] = (float)(rand() % 100) / 10.0f; // Random float between 0.0 and 10.0
            matrixB[i][j] = (float)(rand() % 100) / 10.0f; // Random float between 0.0 and 10.0
        }
    }
}

void print_result() {
    printf("Result matrix (first 5 rows, 5 columns):\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%.2f ", resultMatrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_matrices();

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    clock_t start = clock();

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_threads = NUM_THREADS;
        pthread_create(&threads[i], NULL, multiply_matrices, (void *)&thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    print_result();
    printf("Matrix multiplication completed in %.3f seconds using %d threads.\n", time_spent, NUM_THREADS);

    return 0;
}