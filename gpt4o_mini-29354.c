//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

// Structure to hold data for each thread
typedef struct {
    int number;
    int square;
    int cube;
} MathData;

// Function to calculate square and cube
void* calculate(void* arg) {
    MathData* data = (MathData*)arg;
    
    // Simulate some work with sleep
    sleep(rand() % 2);
    
    data->square = data->number * data->number;
    data->cube = data->number * data->number * data->number;

    printf("Thread: %ld | Number: %d | Square: %d | Cube: %d\n", 
        pthread_self(), data->number, data->square, data->cube);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    MathData threadData[NUM_THREADS];

    // Seed for random number generation
    srand(time(NULL));

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].number = rand() % 100; // Random number between 0-99
        pthread_create(&threads[i], NULL, calculate, (void*)&threadData[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display results after all calculations
    printf("\nFinal Results:\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Number: %d | Square: %d | Cube: %d\n", 
            threadData[i].number, threadData[i].square, threadData[i].cube);
    }

    return 0;
}