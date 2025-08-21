//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_LIGHTS 3
#define GREEN_TIME 5
#define YELLOW_TIME 2
#define RED_TIME 7

// Colors of the traffic light
enum color { RED, YELLOW, GREEN };

// Array of lights
enum color lights[NUM_LIGHTS];

// Mutex to protect the lights array
pthread_mutex_t light_mutex = PTHREAD_MUTEX_INITIALIZER;

// Set the color of a given light.
void set_light(int light_num, enum color color) {
    pthread_mutex_lock(&light_mutex);
    lights[light_num] = color;
    pthread_mutex_unlock(&light_mutex);
}

// Get the color of a given light.
enum color get_light(int light_num) {
    pthread_mutex_lock(&light_mutex);
    enum color color = lights[light_num];
    pthread_mutex_unlock(&light_mutex);
    return color;
}

// Traffic light controller thread
void *traffic_light_controller(void *arg) {
    int light_num = (int)arg;
    
    // Keep running until the traffic light is turned off
    while(1) {
        for (int i = RED; i <= YELLOW; i++) {
            // Set the current light to the next color.
            set_light(light_num, i);

            // Sleep for the appropriate amount of time.
            if (i == RED) {
                sleep(RED_TIME);
            } else if (i == YELLOW) {
                sleep(YELLOW_TIME);
            }
        }

        // Set the current light to green.
        set_light(light_num, GREEN);

        // Sleep for the green time.
        sleep(GREEN_TIME);
    }

    return NULL;
}

int main() {
    // Create the traffic light controller threads.
    pthread_t threads[NUM_LIGHTS];
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&threads[i], NULL, traffic_light_controller, (void *)i);
    }

    // Join the traffic light controller threads.
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}