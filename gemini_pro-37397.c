//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int data;
    pthread_mutex_t lock;
} shared_data_t;

void* thread_func(void* arg) {
    shared_data_t* shared_data = (shared_data_t*)arg;

    while (1) {
        pthread_mutex_lock(&shared_data->lock);

        // Cyberpunk-style code goes here
        printf("Accessing shared data: %d\n", shared_data->data);
        shared_data->data++;

        pthread_mutex_unlock(&shared_data->lock);

        // Sleep for a random amount of time
        usleep(rand() % 1000000);
    }

    return NULL;
}

int main() {
    // Initialize the shared data
    shared_data_t shared_data;
    shared_data.data = 0;
    pthread_mutex_init(&shared_data.lock, NULL);

    // Create the threads
    pthread_t threads[8];
    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, thread_func, &shared_data);
    }

    // Join the threads
    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&shared_data.lock);

    return 0;
}