//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define a structure to hold thread data
typedef struct {
    int id;
    char *name;
} thread_data_t;

// Function prototypes
void *thread_func(void *arg);
void create_threads(thread_data_t threads[], int num_threads);

int main() {
    thread_data_t threads[MAX_THREADS];

    // Initialize thread data
    for (int i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i + 1;
        threads[i].name = (char *)malloc(10 * sizeof(char));
        sprintf(threads[i].name, "Thread %d", i + 1);
    }

    // Create threads
    create_threads(threads, MAX_THREADS);

    // Wait for threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i].id, NULL);
    }

    return 0;
}

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    printf("Thread %s started\n", data->name);
    sleep(1);
    printf("Thread %s finished\n", data->name);

    return NULL;
}

void create_threads(thread_data_t threads[], int num_threads) {
    for (int i = 0; i < num_threads; i++) {
        int rc = pthread_create(&threads[i].id, NULL, thread_func, &threads[i]);

        if (rc) {
            printf("Error creating thread: %s\n", strerror(rc));
            exit(1);
        }
    }
}