//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Shared data structure
struct shared_data {
    int value;
    pthread_mutex_t lock;
};

// Thread function
void *thread_func(void *arg) {
    struct shared_data *data = (struct shared_data *)arg;

    // Acquire the lock before accessing the shared data
    pthread_mutex_lock(&data->lock);

    // Increment the shared data value
    data->value++;

    // Release the lock after accessing the shared data
    pthread_mutex_unlock(&data->lock);

    return NULL;
}

int main() {
    // Create a shared data structure
    struct shared_data data;
    data.value = 0;
    pthread_mutex_init(&data.lock, NULL);

    // Create a thread pool
    pthread_t tid[10];

    // Create threads and pass the shared data structure as an argument
    for (int i = 0; i < 10; i++) {
        pthread_create(&tid[i], NULL, thread_func, (void *)&data);
    }

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(tid[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&data.lock);

    // Print the final value of the shared data
    printf("Final value of shared data: %d\n", data.value);

    return 0;
}