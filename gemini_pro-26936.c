//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_LIGHTS 3
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3

pthread_mutex_t lock;
int current_light = GREEN_LIGHT;

void *traffic_light_controller(void *arg) {
    while (1) {
        // Acquire the lock to ensure exclusive access to the shared data
        pthread_mutex_lock(&lock);

        // Change the current light
        switch (current_light) {
            case GREEN_LIGHT:
                current_light = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                current_light = RED_LIGHT;
                break;
            case RED_LIGHT:
                current_light = GREEN_LIGHT;
                break;
        }

        // Release the lock to allow other threads to access the shared data
        pthread_mutex_unlock(&lock);

        // Sleep for a while to simulate the time it takes for the light to change
        sleep(1);
    }

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create a thread to control the traffic lights
    pthread_t thread;
    pthread_create(&thread, NULL, traffic_light_controller, NULL);

    // Join the thread to wait for it to finish
    pthread_join(thread, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&lock);

    return 0;
}