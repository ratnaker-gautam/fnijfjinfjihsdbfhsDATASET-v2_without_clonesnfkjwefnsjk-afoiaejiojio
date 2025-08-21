//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000000 // maximum size of array
#define MAX_THREADS 8 // maximum number of threads
#define PI 3.14159265358979323846 // value of pi

typedef struct {
    int id; // thread ID
    int start; // starting index for thread
    int end; // ending index for thread
} thread_data;

void *sum_array(void *arg) {
    thread_data *data = (thread_data *) arg;
    int start = data->start;
    int end = data->end;
    int sum = 0;

    // Sum the elements in the given range
    for (int i = start; i <= end; i++) {
        sum += i;
    }

    // Print the result
    printf("Thread %d computed sum: %d\n", data->id, sum);

    return NULL;
}

int main() {
    int num_threads;
    int size;
    int i;

    // Get the size of the array from user input
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    // Validate the array size
    if (size <= 0 || size > MAX_SIZE) {
        printf("Invalid array size.\n");
        return 1;
    }

    // Get the number of threads from user input
    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    // Validate the number of threads
    if (num_threads <= 0 || num_threads > MAX_THREADS) {
        printf("Invalid number of threads.\n");
        return 1;
    }

    // Initialize the thread data structures
    thread_data threads[num_threads];
    for (i = 0; i < num_threads; i++) {
        threads[i].id = i + 1; // Thread IDs start from 1
        threads[i].start = i * (size / num_threads);
        threads[i].end = (i == num_threads - 1)? size : (i + 1) * (size / num_threads);
    }

    // Create the threads
    pthread_t threads_id[num_threads];
    int rc;
    for (i = 0; i < num_threads; i++) {
        rc = pthread_create(&threads_id[i], NULL, sum_array, &threads[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join the threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads_id[i], NULL);
    }

    return 0;
}