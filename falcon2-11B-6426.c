//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 5

pthread_mutex_t lock;
int x = 0, y = 0, z = 0;
int next_x, next_y, next_z;
int current_x, current_y, current_z;

void *thread_function(void *arg) {
    int thread_id = *((int*)arg);

    for (int i = 0; i < 100; i++) {
        // Get the next coordinate
        pthread_mutex_lock(&lock);
        next_x = current_x + thread_id;
        next_y = current_y + thread_id;
        next_z = current_z + thread_id;
        pthread_mutex_unlock(&lock);

        // Update the current coordinate
        current_x = next_x;
        current_y = next_y;
        current_z = next_z;

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i;

    // Initialize the coordinates
    current_x = 0;
    current_y = 0;
    current_z = 0;

    // Create and start the threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &i);
    }

    // Wait for all threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final coordinates: (%d, %d, %d)\n", current_x, current_y, current_z);

    return 0;
}