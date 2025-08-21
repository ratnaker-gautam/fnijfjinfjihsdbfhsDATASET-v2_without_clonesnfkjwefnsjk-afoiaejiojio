//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <pthread.h>

#define NUM_THREADS 5

// Thread data structure
typedef struct {
    int id;
    int priority;
    int burst_time;
    int arrival_time;
    int remaining_time;
} thread_data_t;

// Comparator function for sorting threads by priority
int compare_threads_by_priority(const void *a, const void *b) {
    const thread_data_t *thread1 = (const thread_data_t *)a;
    const thread_data_t *thread2 = (const thread_data_t *)b;

    return thread1->priority - thread2->priority;
}

// Comparator function for sorting threads by arrival time
int compare_threads_by_arrival_time(const void *a, const void *b) {
    const thread_data_t *thread1 = (const thread_data_t *)a;
    const thread_data_t *thread2 = (const thread_data_t *)b;

    return thread1->arrival_time - thread2->arrival_time;
}

// Function to execute a thread
void *thread_function(void *arg) {
    thread_data_t *thread_data = (thread_data_t *)arg;

    // Simulate running the thread for its burst time
    sleep(thread_data->burst_time);

    // Print a message indicating that the thread has finished executing
    printf("Thread %d finished executing\n", thread_data->id);

    return NULL;
}

int main() {
    // Create an array of thread data
    thread_data_t threads[NUM_THREADS] = {
        {1, 5, 10, 0, 10},
        {2, 3, 5, 0, 5},
        {3, 4, 7, 0, 7},
        {4, 2, 3, 0, 3},
        {5, 1, 2, 0, 2}
    };

    // Sort the threads by priority
    qsort(threads, NUM_THREADS, sizeof(thread_data_t), compare_threads_by_priority);

    // Create a thread for each thread data
    pthread_t thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&thread_ids[i], NULL, thread_function, &threads[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Join all threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(thread_ids[i], NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}