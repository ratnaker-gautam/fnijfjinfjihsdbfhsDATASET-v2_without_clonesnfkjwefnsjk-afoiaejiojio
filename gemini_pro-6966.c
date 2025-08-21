//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <pthread.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Shared variables
int current_state = RED;
bool pedestrian_button_pressed = false;
pthread_mutex_t state_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t state_cond = PTHREAD_COND_INITIALIZER;

// Thread function for traffic light control
void *traffic_light_control(void *arg) {
    while (true) {
        // Acquire the state mutex
        pthread_mutex_lock(&state_mutex);

        // Wait for the current state to change
        while (current_state != RED && current_state != YELLOW) {
            pthread_cond_wait(&state_cond, &state_mutex);
        }

        // Change the current state
        if (current_state == RED) {
            current_state = GREEN;
            printf("Traffic light turned green\n");
        } else if (current_state == YELLOW) {
            current_state = RED;
            printf("Traffic light turned red\n");
        }

        // Release the state mutex
        pthread_mutex_unlock(&state_mutex);

        // Sleep for the appropriate amount of time
        if (current_state == GREEN) {
            sleep(10);
        } else if (current_state == YELLOW) {
            sleep(5);
        }
    }

    return NULL;
}

// Thread function for pedestrian button
void *pedestrian_button(void *arg) {
    while (true) {
        // Sleep for a random amount of time
        sleep(rand() % 10);

        // Acquire the state mutex
        pthread_mutex_lock(&state_mutex);

        // Press the pedestrian button
        pedestrian_button_pressed = true;
        printf("Pedestrian button pressed\n");

        // Signal the traffic light control thread
        pthread_cond_signal(&state_cond);

        // Release the state mutex
        pthread_mutex_unlock(&state_mutex);
    }

    return NULL;
}

int main() {
    // Create the traffic light control thread
    pthread_t traffic_light_thread;
    pthread_create(&traffic_light_thread, NULL, traffic_light_control, NULL);

    // Create the pedestrian button thread
    pthread_t pedestrian_button_thread;
    pthread_create(&pedestrian_button_thread, NULL, pedestrian_button, NULL);

    // Join the threads
    pthread_join(traffic_light_thread, NULL);
    pthread_join(pedestrian_button_thread, NULL);

    return 0;
}