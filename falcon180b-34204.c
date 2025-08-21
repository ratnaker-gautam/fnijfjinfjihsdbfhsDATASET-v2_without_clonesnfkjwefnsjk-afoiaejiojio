//Falcon-180B DATASET v1.0 Category: Educational ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_NUM_THREADS 10

typedef struct {
    int start;
    int end;
} thread_data_t;

void *sum_array(void *arg) {
    int *array = (int *) arg;
    int sum = 0;
    int i;

    for (i = 0; i < MAX_SIZE; i++) {
        sum += array[i];
    }

    printf("Sum of array: %d\n", sum);
    return NULL;
}

int main(int argc, char *argv[]) {
    int i, j;
    int array[MAX_SIZE];
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t thread_data[MAX_NUM_THREADS];
    int num_threads = 0;

    // Fill the array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Create threads to sum parts of the array
    for (i = 0; i < MAX_NUM_THREADS; i++) {
        thread_data[i].start = i * (MAX_SIZE / MAX_NUM_THREADS);
        thread_data[i].end = (i == MAX_NUM_THREADS - 1)? MAX_SIZE - 1 : (i + 1) * (MAX_SIZE / MAX_NUM_THREADS) - 1;
        num_threads++;

        pthread_create(&threads[i], NULL, sum_array, (void *) array);
    }

    // Join the threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}