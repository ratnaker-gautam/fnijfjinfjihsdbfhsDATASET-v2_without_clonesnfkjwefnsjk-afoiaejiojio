//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4

// Mutex to protect shared data
pthread_mutex_t mutex;

// Shared data
unsigned long total_ram_usage;

// Thread function
void *thread_func(void *arg) {
    // Get the thread ID
    int thread_id = *(int *)arg;

    // Allocate memory
    char *buffer = malloc(1024 * 1024);
    if (buffer == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Use the memory
    memset(buffer, 'a', 1024 * 1024);

    // Update shared data
    pthread_mutex_lock(&mutex);
    total_ram_usage += 1024 * 1024;
    pthread_mutex_unlock(&mutex);

    // Sleep for a while
    sleep(1);

    // Free the memory
    free(buffer);

    return NULL;
}

int main() {
    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print total RAM usage
    printf("Total RAM usage: %lu bytes\n", total_ram_usage);

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return EXIT_SUCCESS;
}