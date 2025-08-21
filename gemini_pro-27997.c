//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];
int target;
int found = 0;

pthread_mutex_t lock;

void *search(void *thread_id) {
    int start = *(int *)thread_id;
    int end = start + ARRAY_SIZE / NUM_THREADS;
    for (int i = start; i < end; i++) {
        if (array[i] == target) {
            pthread_mutex_lock(&lock);
            found = 1;
            pthread_mutex_unlock(&lock);
            break;
        }
    }
    pthread_exit(NULL);
}

int main() {
    // Initialize the array with random numbers
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000000;
    }

    // Get the target value from the user
    printf("Enter the target value: ");
    scanf("%d", &target);

    // Create the threads
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i * ARRAY_SIZE / NUM_THREADS;
        pthread_create(&threads[i], NULL, search, (void *)&thread_ids[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the result
    if (found) {
        printf("Target value found!\n");
    } else {
        printf("Target value not found.\n");
    }

    return 0;
}