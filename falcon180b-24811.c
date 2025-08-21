//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_THREADS 8
#define MAX_SIZE 1000

int arr[MAX_SIZE];
int n;
int num_threads;

void *thread_func(void *arg);

int main() {
    srand(time(NULL));

    // Initialize array
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    // Get number of threads from user
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    // Calculate size of each bucket
    int bucket_size = MAX_SIZE / num_threads;

    // Initialize threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < num_threads; i++) {
        int start = i * bucket_size;
        int end = (i == num_threads - 1)? MAX_SIZE : start + bucket_size - 1;
        pthread_create(&threads[i], NULL, thread_func, (void *)&start);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sorted array
    printf("Sorted array: ");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void *thread_func(void *arg) {
    int start = *((int *) arg);
    int end = start + MAX_SIZE / MAX_THREADS - 1;

    // Sort bucket
    for (int i = start; i <= end; i++) {
        int j = arr[i];
        int k = i;
        while (arr[k - 1] > j) {
            arr[k] = arr[k - 1];
            k--;
        }
        arr[k] = j;
    }

    return NULL;
}