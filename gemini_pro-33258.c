//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_INTERSECTIONS 4

// Traffic light states
enum state { RED, YELLOW, GREEN };

// Intersection data
struct intersection {
    enum state state;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
};

// Thread data
struct thread_data {
    int intersection_id;
    struct intersection *intersection;
};

// Thread function
void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *)arg;

    while (1) {
        // Acquire the lock
        pthread_mutex_lock(&data->intersection->mutex);

        // Wait for the green light
        while (data->intersection->state != GREEN) {
            pthread_cond_wait(&data->intersection->cond, &data->intersection->mutex);
        }

        // The light is green, so pass through the intersection
        printf("Car %d passed through intersection %d\n", data->intersection_id, data->intersection_id);

        // Release the lock
        pthread_mutex_unlock(&data->intersection->mutex);

        // Sleep for a while
        sleep(1);
    }

    return NULL;
}

int main() {
    // Create the intersections
    struct intersection intersections[NUM_INTERSECTIONS];
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        intersections[i].state = RED;
        pthread_mutex_init(&intersections[i].mutex, NULL);
        pthread_cond_init(&intersections[i].cond, NULL);
    }

    // Create the threads
    pthread_t threads[NUM_INTERSECTIONS];
    struct thread_data thread_data[NUM_INTERSECTIONS];
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        thread_data[i].intersection_id = i;
        thread_data[i].intersection = &intersections[i];
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Run the traffic light controller
    while (1) {
        // Change the state of each intersection
        for (int i = 0; i < NUM_INTERSECTIONS; i++) {
            pthread_mutex_lock(&intersections[i].mutex);

            switch (intersections[i].state) {
                case RED:
                    intersections[i].state = GREEN;
                    break;
                case YELLOW:
                    intersections[i].state = RED;
                    break;
                case GREEN:
                    intersections[i].state = YELLOW;
                    break;
            }

            // Signal to the waiting threads that the state has changed
            pthread_cond_broadcast(&intersections[i].cond);

            pthread_mutex_unlock(&intersections[i].mutex);
        }

        // Sleep for a while
        sleep(1);
    }

    // Join the threads
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the intersections
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_mutex_destroy(&intersections[i].mutex);
        pthread_cond_destroy(&intersections[i].cond);
    }

    return 0;
}