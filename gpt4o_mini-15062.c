//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define NUM_ITERATIONS 10

typedef struct {
    int thread_id;
    int *shared_resource;
    pthread_mutex_t *mutex;
} thread_data_t;

void *perform_task(void *threadarg) {
    thread_data_t *data = (thread_data_t *) threadarg;
    int tid = data->thread_id;
    int *shared_resource = data->shared_resource;
    pthread_mutex_t *mutex = data->mutex;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        pthread_mutex_lock(mutex);
        
        // Simulating some processing
        int temp = *shared_resource;
        printf("Thread %d reading value: %d\n", tid, temp);
        temp += 1;
        sleep(1);  // Simulating a delay
        *shared_resource = temp;
        
        printf("Thread %d updated value to: %d\n", tid, *shared_resource);
        pthread_mutex_unlock(mutex);
        
        sleep(1);  // To allow context switching
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int shared_resource = 0;
    pthread_mutex_t mutex;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].shared_resource = &shared_resource;
        thread_data[i].mutex = &mutex;

        int rc = pthread_create(&threads[i], NULL, perform_task, (void *) &thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d, %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    printf("Final value of shared resource: %d\n", shared_resource);
    return 0;
}