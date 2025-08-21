//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: accurate
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    int value;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} shared_data_t;

void *thread_func(void *arg) {
    shared_data_t *data = (shared_data_t *)arg;

    while (1) {
        // Wait for the condition variable to be signaled
        pthread_mutex_lock(&data->mutex);
        while (data->value == 0) {
            pthread_cond_wait(&data->cond, &data->mutex);
        }

        // The condition variable has been signaled, so read the value
        int value = data->value;
        data->value = 0;

        // Unlock the mutex
        pthread_mutex_unlock(&data->mutex);

        // Process the value
        printf("Thread %lu: value = %d\n", pthread_self(), value);

        // Sleep for a random amount of time
        usleep(rand() % 1000000);
    }

    return NULL;
}

int main() {
    // Create a shared data structure
    shared_data_t data;
    data.value = 0;
    pthread_mutex_init(&data.mutex, NULL);
    pthread_cond_init(&data.cond, NULL);

    // Create two threads
    pthread_t threads[2];
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data);
    }

    // Generate random values and signal the condition variable
    while (1) {
        // Sleep for a random amount of time
        usleep(rand() % 1000000);

        // Lock the mutex
        pthread_mutex_lock(&data.mutex);

        // Generate a random value
        data.value = rand() % 100;

        // Signal the condition variable
        pthread_cond_signal(&data.cond);

        // Unlock the mutex
        pthread_mutex_unlock(&data.mutex);
    }

    return 0;
}