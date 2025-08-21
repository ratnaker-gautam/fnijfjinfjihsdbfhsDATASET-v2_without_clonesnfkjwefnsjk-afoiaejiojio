//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 512 // size of the matrix

int A[N][N], B[N][N], C[N][N];

struct thread_data {
    int row_start;
    int row_end;
};

void* multiply(void* arg) {
    struct thread_data* data = (struct thread_data*)arg;
    int row_start = data->row_start;
    int row_end = data->row_end;

    for (int i = row_start; i < row_end; i++) {
        for (int j = 0; j < N; j++) {
            C[i][j] = 0;
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

void initialize_matrices() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }
}

void print_matrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    initialize_matrices();

    int thread_count = 4; // Number of threads
    pthread_t threads[thread_count];
    struct thread_data thread_data_array[thread_count];

    // Divide the rows among threads
    int rows_per_thread = N / thread_count;
    for (int i = 0; i < thread_count; i++) {
        thread_data_array[i].row_start = i * rows_per_thread;
        thread_data_array[i].row_end = (i + 1) * rows_per_thread;
        if (i == thread_count - 1) {
            thread_data_array[i].row_end = N; // Ensure the last thread processes any remaining rows
        }
        pthread_create(&threads[i], NULL, multiply, (void*)&thread_data_array[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Optional: Print the resulting matrix
    // Uncomment the following line for debugging purposes
    // print_matrix(C);

    return 0;
}