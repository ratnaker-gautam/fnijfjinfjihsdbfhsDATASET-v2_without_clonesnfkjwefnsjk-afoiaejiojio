//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 5

// Define the thread data structure
typedef struct {
    int id; // Thread ID
    int num; // Number to be printed
} thread_data_t;

// Define the thread function
void *print_num(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d is printing number %d\n", data->id, data->num);
    return NULL;
}

// Main function
int main() {
    pthread_t threads[MAX_THREADS]; // Array to store thread IDs
    thread_data_t data[MAX_THREADS]; // Array to store thread data
    int i, ret;

    // Initialize thread data
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].num = i + 10; // Assign a unique number to each thread
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, print_num, (void *) &data[i]);
        if (ret!= 0) {
            printf("Error creating thread %d\n", i + 1);
            exit(1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret!= 0) {
            printf("Error joining thread %d\n", i + 1);
            exit(1);
        }
    }

    printf("All threads have finished executing.\n");
    return 0;
}