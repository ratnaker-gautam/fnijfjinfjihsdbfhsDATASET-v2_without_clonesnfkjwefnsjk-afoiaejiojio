//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 100
#define NO_OF_THREADS 5

int array[ARRAY_SIZE];
pthread_mutex_t lock;

void *bubble_sort(void *arg) {
    int thread_id = *(int *)arg;
    int size_per_thread = ARRAY_SIZE / NO_OF_THREADS;
    int start = thread_id * size_per_thread;
    int end = start + size_per_thread;

    for (int i = start; i < end - 1; i++) {
        for (int j = start; j < end - (i - start) - 1; j++) {
            if (array[j] > array[j + 1]) {
                pthread_mutex_lock(&lock);
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                pthread_mutex_unlock(&lock);
            }
        }
    }
    pthread_exit(NULL);
}

void print_array() {
    printf("Sorted Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    // Fill the array with random numbers.
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000; // Random number from 0 to 999
    }

    printf("Original Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Create threads
    pthread_t threads[NO_OF_THREADS];
    int thread_ids[NO_OF_THREADS];

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < NO_OF_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, bubble_sort, (void *)&thread_ids[i]);
    }

    // Join threads
    for (int i = 0; i < NO_OF_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    print_array();

    return 0;
}