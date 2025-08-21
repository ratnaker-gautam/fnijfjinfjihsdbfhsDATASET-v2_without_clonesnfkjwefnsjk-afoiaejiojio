//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_THREADS 4
#define ARRAY_SIZE 10

// Shared data structure
typedef struct {
    int *array;
    int start_index;
    int end_index;
} ThreadData;

// Mutex for synchronizing access to the console
pthread_mutex_t print_mutex;

// Function prototypes
void* calculate_square(void* arg);
void* calculate_cube(void* arg);

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];
    int numbers[ARRAY_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Initialize the mutex
    pthread_mutex_init(&print_mutex, NULL);

    // Create threads
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].array = numbers;
        thread_data[i].start_index = (ARRAY_SIZE / MAX_THREADS) * i;
        thread_data[i].end_index = (ARRAY_SIZE / MAX_THREADS) * (i + 1);
        
        printf("Creating thread %d...\n", i);
        if (i % 2 == 0) {
            pthread_create(&threads[i], NULL, calculate_square, (void *)&thread_data[i]);
        } else {
            pthread_create(&threads[i], NULL, calculate_cube, (void *)&thread_data[i]);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&print_mutex);
    return 0;
}

void* calculate_square(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    for (int i = data->start_index; i < data->end_index; i++) {
        int result = data->array[i] * data->array[i];
        
        // Lock the mutex before printing to protect shared resource
        pthread_mutex_lock(&print_mutex);
        printf("Square of %d = %d\n", data->array[i], result);
        pthread_mutex_unlock(&print_mutex);
    }
    return NULL;
}

void* calculate_cube(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    for (int i = data->start_index; i < data->end_index; i++) {
        int result = data->array[i] * data->array[i] * data->array[i];
        
        // Lock the mutex before printing to protect shared resource
        pthread_mutex_lock(&print_mutex);
        printf("Cube of %d = %d\n", data->array[i], result);
        pthread_mutex_unlock(&print_mutex);
    }
    return NULL;
}