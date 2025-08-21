//Falcon-180B DATASET v1.0 Category: Sorting ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 100

// Global data shared by all threads
int arr[MAX_NUMBERS];
int num_threads;
pthread_mutex_t lock;

// Function to be executed by each thread
void *sort_thread(void *arg) {
    int thread_id = *(int *) arg;
    int start = thread_id * MAX_NUMBERS / num_threads;
    int end = (thread_id + 1) * MAX_NUMBERS / num_threads;

    // Sort the assigned range using bubble sort
    for (int i = start; i < end; i++) {
        for (int j = 0; j < end - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    return NULL;
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Fill the array with random numbers
    for (int i = 0; i < MAX_NUMBERS; i++) {
        arr[i] = rand() % 100;
    }

    // Get number of threads from user input
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    // Create mutex for synchronization
    pthread_mutex_init(&lock, NULL);

    // Create threads and assign work
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    int work_size = MAX_NUMBERS / num_threads;
    for (int i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, sort_thread, &thread_ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sorted array
    printf("Sorted array: ");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}