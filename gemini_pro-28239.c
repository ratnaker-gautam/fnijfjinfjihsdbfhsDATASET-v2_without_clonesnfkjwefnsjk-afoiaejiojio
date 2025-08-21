//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

// Traffic light states
enum traffic_light_state {
    RED,
    YELLOW,
    GREEN
};

// Traffic light colors
char *traffic_light_colors[] = {
    "RED",
    "YELLOW",
    "GREEN"
};

// The current traffic light state
enum traffic_light_state current_state = RED;

// The time that each traffic light state lasts (in seconds)
int state_durations[] = {
    5,
    2,
    5
};

// The mutex used to protect the current traffic light state
pthread_mutex_t state_mutex = PTHREAD_MUTEX_INITIALIZER;

// The condition variable used to wait for the current state to change
pthread_cond_t state_cond = PTHREAD_COND_INITIALIZER;

// The thread that runs the traffic light
pthread_t traffic_light_thread;

// Function to change the traffic light state
void *change_state(void *arg)
{
    while (true) {
        // Lock the mutex
        pthread_mutex_lock(&state_mutex);

        // Wait for the current state to change
        pthread_cond_wait(&state_cond, &state_mutex);

        // Change the current state
        current_state = (current_state + 1) % 3;

        // Unlock the mutex
        pthread_mutex_unlock(&state_mutex);

        // Sleep for the duration of the current state
        sleep(state_durations[current_state]);
    }

    return NULL;
}

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Create the traffic light thread
    pthread_create(&traffic_light_thread, NULL, change_state, NULL);

    // Run the main loop
    while (true) {
        // Lock the mutex
        pthread_mutex_lock(&state_mutex);

        // Print the current traffic light state
        printf("Traffic light: %s\n", traffic_light_colors[current_state]);

        // Unlock the mutex
        pthread_mutex_unlock(&state_mutex);

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    // Join the traffic light thread
    pthread_join(traffic_light_thread, NULL);

    return 0;
}