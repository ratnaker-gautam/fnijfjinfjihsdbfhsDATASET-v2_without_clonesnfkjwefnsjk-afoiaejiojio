//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

// Define the thread structure
struct thread_data {
    int id;
    int priority;
    int burst_time;
};

// Function to execute for each thread
void *runner(void *data) {
    struct thread_data *thread_data = (struct thread_data *) data;
    printf("Thread %d with priority %d is executing with burst time %d\n", thread_data->id, thread_data->priority, thread_data->burst_time);
    sleep(thread_data->burst_time);
    return NULL;
}

// Function to compare thread priorities
int compare_priorities(const void *a, const void *b) {
    struct thread_data *thread1 = (struct thread_data *) a;
    struct thread_data *thread2 = (struct thread_data *) b;

    if (thread1->priority > thread2->priority) {
        return -1;
    } else if (thread1->priority < thread2->priority) {
        return 1;
    } else {
        return 0;
    }
}

// Main function to run the threads
int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].priority = rand() % 5 + 1;
        thread_data[i].burst_time = rand() % 5 + 1;
    }

    // Sort threads by priority
    qsort(thread_data, NUM_THREADS, sizeof(struct thread_data), compare_priorities);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}