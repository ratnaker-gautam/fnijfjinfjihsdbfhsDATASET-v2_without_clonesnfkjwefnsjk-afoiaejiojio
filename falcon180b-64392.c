//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Our shared data structure
struct shared_data {
    int value;
    pthread_mutex_t mutex;
};

// Function to be executed by each thread
void *thread_function(void *arg) {
    struct shared_data *data = arg;
    int my_value = rand() % 100;

    // Lock the mutex before accessing shared data
    pthread_mutex_lock(&data->mutex);

    // Add my value to the shared value
    data->value += my_value;

    // Unlock the mutex after modifying shared data
    pthread_mutex_unlock(&data->mutex);

    return NULL;
}

int main() {
    int num_threads = 10;
    pthread_t threads[num_threads];
    struct shared_data shared_data;

    // Initialize the shared data structure
    shared_data.value = 0;
    pthread_mutex_init(&shared_data.mutex, NULL);

    // Create the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, &shared_data);
    }

    // Join the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final value of the shared data
    printf("The final value is: %d\n", shared_data.value);

    return 0;
}