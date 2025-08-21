//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define ITERATIONS 10

typedef struct {
    int thread_id;
    int data[ITERATIONS];
} ThreadData;

void* threadFunction(void* arg) {
    ThreadData* threadData = (ThreadData*)arg;
    printf("Thread %d starting.\n", threadData->thread_id);

    // Simulate work and fill the data array
    for (int i = 0; i < ITERATIONS; i++) {
        threadData->data[i] = rand() % 100; // Random data generation
        printf("Thread %d: data[%d] = %d\n", threadData->thread_id, i, threadData->data[i]);
        sleep(1); // Simulating some work with a sleep
    }

    printf("Thread %d finished.\n", threadData->thread_id);
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    pthread_t threads[NUM_THREADS];
    ThreadData threadDataArray[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        threadDataArray[i].thread_id = i + 1; // Thread IDs starting from 1
        pthread_create(&threads[i], NULL, threadFunction, (void*)&threadDataArray[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display final output for each thread
    printf("\nFinal data collected by threads:\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d collected data: ", threadDataArray[i].thread_id);
        for (int j = 0; j < ITERATIONS; j++) {
            printf("%d ", threadDataArray[i].data[j]);
        }
        printf("\n");
    }

    printf("All threads finished execution.\n");
    return 0;
}