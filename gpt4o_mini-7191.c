//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define SIZE 500 // Define the size of the matrices
#define NUM_THREADS 4 // Number of threads for computation

int a[SIZE][SIZE], b[SIZE][SIZE], result[SIZE][SIZE];
pthread_mutex_t mutex; // Mutex for thread safety

typedef struct {
    int row;
    int col;
} ThreadArgs;

// Function for matrix multiplication
void* multiply(void* args) {
    ThreadArgs* threadArgs = (ThreadArgs*) args;

    for (int i = threadArgs->row; i < SIZE; i += NUM_THREADS) {
        for (int j = 0; j < SIZE; j++) {
            int sum = 0;
            for (int k = 0; k < SIZE; k++) {
                sum += a[i][k] * b[k][j];
            }
            // Using mutex to avoid race conditions
            pthread_mutex_lock(&mutex);
            result[i][j] = sum;
            pthread_mutex_unlock(&mutex);
        }
    }

    free(threadArgs); // Freeing the allocated memory for thread arguments
    return NULL;
}

// Function to initialize matrices with random values
void initializeMatrices() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            a[i][j] = rand() % 10; // Random values between 0 and 9
            b[i][j] = rand() % 10; // Random values between 0 and 9
            result[i][j] = 0; // Initialize result matrix to zero
        }
    }
}

// Function to print the resulting matrix (for testing)
void printResultMatrix() {
    printf("Result Matrix:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL); // Initialize the mutex

    initializeMatrices();

    // Create threads to perform matrix multiplication
    for (int i = 0; i < NUM_THREADS; i++) {
        ThreadArgs* threadArgs = (ThreadArgs*) malloc(sizeof(ThreadArgs));
        threadArgs->row = i; // Unique start row for each thread
        pthread_create(&threads[i], NULL, multiply, threadArgs);
    }

    // Join threads to ensure they complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Matrix multiplication completed.\n");
    printResultMatrix(); // Print the resulting matrix

    pthread_mutex_destroy(&mutex); // Clean up the mutex
    return 0;
}