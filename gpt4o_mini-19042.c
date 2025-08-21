//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define THREAD_COUNT 4
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];
volatile int sum = 0;
pthread_mutex_t mutex;

void* calculate_sum(void* arg) {
    int thread_id = *(int*)arg;
    int start_index = (ARRAY_SIZE / THREAD_COUNT) * thread_id;
    int end_index = (array[start_index + 1] != 0) ? (ARRAY_SIZE / THREAD_COUNT) * (thread_id + 1) : ARRAY_SIZE;

    int local_sum = 0;
    for (int i = start_index; i < end_index; i++) {
        local_sum += array[i];
    }

    pthread_mutex_lock(&mutex);
    sum += local_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void generate_random_array(int *arr, size_t size) {
    srand(time(NULL));
    for (size_t i = 0; i < size; i++) {
        arr[i] = rand() % 100;  // random numbers between 0 and 99
    }
}

int main() {
    pthread_t threads[THREAD_COUNT];
    int thread_ids[THREAD_COUNT];
    pthread_mutex_init(&mutex, NULL);

    generate_random_array(array, ARRAY_SIZE);

    clock_t start_time = clock();
    
    // Create threads to calculate sum in parallel
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_sum, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < THREAD_COUNT; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("Failed to join thread");
            return 1;
        }
    }

    clock_t end_time = clock();
    double execution_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Total Sum: %d\n", sum);
    printf("Execution Time: %f seconds\n", execution_time);

    pthread_mutex_destroy(&mutex);
    return 0;
}