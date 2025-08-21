//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to hold information about each thread
typedef struct {
    int id;
    int start;
    int end;
} thread_data;

// Function to be executed by each thread
void *sum_range(void *arg) {
    thread_data *data = (thread_data *) arg;
    int sum = 0;

    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }

    printf("Thread %d computed sum of range [%d, %d] = %d\n", data->id, data->start, data->end, sum);

    return NULL;
}

int main() {
    int num_threads, thread_id, max_range;

    // Get user input for number of threads and maximum range
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    printf("Enter maximum range: ");
    scanf("%d", &max_range);

    // Allocate memory for thread data structures
    thread_data *threads = (thread_data *) malloc(num_threads * sizeof(thread_data));

    if (threads == NULL) {
        printf("Error: could not allocate memory for threads\n");
        exit(1);
    }

    // Initialize thread data structures
    for (int i = 0; i < num_threads; i++) {
        threads[i].id = i + 1;
        threads[i].start = i * max_range / num_threads;
        threads[i].end = (i + 1) * max_range / num_threads;
    }

    // Create threads and join with main thread
    pthread_t threads_id[num_threads];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads_id[i], NULL, sum_range, &threads[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads_id[i], NULL);
    }

    free(threads);

    return 0;
}