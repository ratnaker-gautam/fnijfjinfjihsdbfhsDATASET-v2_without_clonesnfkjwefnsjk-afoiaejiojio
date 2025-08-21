//GEMINI-pro DATASET v1.0 Category: File handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Global variables
FILE *fp;
pthread_mutex_t lock;

// Thread function
void *thread_func(void *arg) {
    // Get the thread ID
    int tid = (int)arg;

    // Lock the file
    pthread_mutex_lock(&lock);

    // Write to the file
    fprintf(fp, "Thread %d: Hello world!\n", tid);

    // Unlock the file
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    // Open the file
    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Initialize the mutex lock
    pthread_mutex_init(&lock, NULL);

    // Create threads
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    // Join threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close the file
    fclose(fp);

    // Destroy the mutex lock
    pthread_mutex_destroy(&lock);

    return EXIT_SUCCESS;
}