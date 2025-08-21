//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define NUM_THREADS 4

// Function prototypes
void *sum_thread(void *param);
void generate_random_array(int arr[], int size);
double get_elapsed_time(struct timespec start, struct timespec end);

int main() {
    int arr[MAX_NUMBERS];
    pthread_t threads[NUM_THREADS];

    // Generate random array
    generate_random_array(arr, MAX_NUMBERS);

    // Start threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *)&arr);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Thread function to calculate sum of array elements
void *sum_thread(void *param) {
    int arr[MAX_NUMBERS];
    memcpy(arr, param, sizeof(int) * MAX_NUMBERS);
    int sum = 0;

    for (int i = 0; i < MAX_NUMBERS; i++) {
        sum += arr[i];
    }

    printf("Thread %d calculated sum: %d\n", (int)pthread_self(), sum);

    return NULL;
}

// Function to generate random array
void generate_random_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to get elapsed time in seconds
double get_elapsed_time(struct timespec start, struct timespec end) {
    double elapsed_time = (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_nsec - start.tv_nsec) / 1e9;
    return elapsed_time;
}