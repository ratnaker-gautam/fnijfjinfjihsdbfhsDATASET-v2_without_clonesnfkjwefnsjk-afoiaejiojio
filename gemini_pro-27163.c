//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// A shared data structure
struct shared_data {
    int value;
    pthread_mutex_t lock;
};

// A thread function that increments the shared data
void* increment_thread(void* arg) {
    struct shared_data* data = (struct shared_data*)arg;

    // Lock the shared data
    pthread_mutex_lock(&data->lock);

    // Increment the shared data
    data->value++;

    // Unlock the shared data
    pthread_mutex_unlock(&data->lock);

    return NULL;
}

// A thread function that decrements the shared data
void* decrement_thread(void* arg) {
    struct shared_data* data = (struct shared_data*)arg;

    // Lock the shared data
    pthread_mutex_lock(&data->lock);

    // Decrement the shared data
    data->value--;

    // Unlock the shared data
    pthread_mutex_unlock(&data->lock);

    return NULL;
}

int main() {
    // Create a shared data structure
    struct shared_data data;
    data.value = 0;
    pthread_mutex_init(&data.lock, NULL);

    // Create two threads
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, increment_thread, &data);
    pthread_create(&thread2, NULL, decrement_thread, &data);

    // Join the threads
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Print the final value of the shared data
    printf("The final value of the shared data is: %d\n", data.value);

    // Destroy the shared data structure
    pthread_mutex_destroy(&data.lock);

    return 0;
}