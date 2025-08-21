//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_DATA 100

// Global data structure for the database
typedef struct {
    int id;
    char name[50];
    int age;
} Data;

// Mutex for thread synchronization
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Array of threads
pthread_t threads[MAX_THREADS];

// Array of data
Data database[MAX_DATA];

// Function to be executed by each thread
void *thread_func(void *param) {
    // Get the thread ID
    int tid = *(int *) param;

    // Loop until the thread is stopped
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&lock);

        // Check if the thread should exit
        if (database[tid].age == -1) {
            pthread_mutex_unlock(&lock);
            break;
        }

        // Perform some operation on the data
        database[tid].age++;

        // Unlock the mutex
        pthread_mutex_unlock(&lock);

        // Sleep for a short time
        usleep(100000);
    }

    return NULL;
}

int main() {
    // Initialize the database
    for (int i = 0; i < MAX_DATA; i++) {
        database[i].id = i;
        sprintf(database[i].name, "Thread %d", i);
        database[i].age = 0;
    }

    // Create the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}