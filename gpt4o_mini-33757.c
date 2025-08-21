//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER 256
#define NUM_THREADS 3

sem_t semaphore;

void* read_file(void* arg) {
    FILE *file;
    char buffer[MAX_BUFFER];
    int thread_id = *(int*)arg;

    // Simulate varying reading times
    sleep(rand() % 3 + 1);

    sem_wait(&semaphore);
    
    file = fopen("sample.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Thread %d: Error opening file\n", thread_id);
        sem_post(&semaphore);
        return NULL;
    }

    printf("Thread %d: Reading file...\n", thread_id);
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("Thread %d: Read: %s", thread_id, buffer);
    }

    if (ferror(file)) {
        fprintf(stderr, "Thread %d: Error reading from file\n", thread_id);
    }

    fclose(file);
    printf("Thread %d: Finished reading file.\n", thread_id);
    sem_post(&semaphore);
    
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize semaphore
    if (sem_init(&semaphore, 0, 1) != 0) {
        fprintf(stderr, "Error initializing semaphore\n");
        return 1;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, read_file, &thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", thread_ids[i]);
            return 1;
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %d\n", thread_ids[i]);
            return 1;
        }
    }

    // Destroy semaphore
    sem_destroy(&semaphore);
    printf("All threads finished.\n");

    return 0;
}