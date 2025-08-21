//GEMINI-pro DATASET v1.0 Category: File handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4
#define FILE_NAME "test.txt"

// Create a mutex to protect the file
pthread_mutex_t file_mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *arg) {
    int thread_id = *(int *)arg;

    // Acquire the lock on the file
    pthread_mutex_lock(&file_mutex);

    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        perror("fopen");
        pthread_mutex_unlock(&file_mutex);
        return NULL;
    }

    // Write to the file
    fprintf(fp, "Thread %d: This is a test message.\n", thread_id);

    // Close the file
    fclose(fp);

    // Release the lock on the file
    pthread_mutex_unlock(&file_mutex);

    return NULL;
}

int main() {
    int i;
    int thread_ids[NUM_THREADS];
    pthread_t threads[NUM_THREADS];

    // Create the threads
    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join the threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}