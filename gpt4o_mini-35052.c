//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MEM_SIZE 1024

typedef struct {
    int thread_id;
    size_t size;
} ThreadData;

void* thread_function(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    char* buffer = (char*)malloc(data->size);

    if (buffer == NULL) {
        fprintf(stderr, "Thread %d: Memory allocation failed!\n", data->thread_id);
        pthread_exit(NULL);
    }

    snprintf(buffer, data->size, "This is thread %d", data->thread_id);
    printf("Thread %d allocated %zu bytes: %s\n", data->thread_id, data->size, buffer);

    // Simulate processing time
    sleep(1);
    
    // Free the allocated memory
    free(buffer);
    printf("Thread %d freed its allocated memory.\n", data->thread_id);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].size = MEM_SIZE;
        rc = pthread_create(&threads[i], NULL, thread_function, (void*)&thread_data[i]);
        
        if (rc) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, rc);
            exit(-1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have completed execution.\n");
    return 0;
}