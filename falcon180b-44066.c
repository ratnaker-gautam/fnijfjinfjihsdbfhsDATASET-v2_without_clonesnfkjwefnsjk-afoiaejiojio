//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Traffic Light States
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Time in seconds for each light state
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20

// Mutex for thread synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to change the traffic light state
void change_light(int* light_state) {
    pthread_mutex_lock(&mutex);

    // Change the light state
    if (*light_state == RED_LIGHT) {
        *light_state = GREEN_LIGHT;
    } else if (*light_state == GREEN_LIGHT) {
        *light_state = YELLOW_LIGHT;
    } else if (*light_state == YELLOW_LIGHT) {
        *light_state = RED_LIGHT;
    }

    // Wait for the appropriate time for each light state
    switch (*light_state) {
        case RED_LIGHT:
            sleep(RED_TIME);
            break;
        case YELLOW_LIGHT:
            sleep(YELLOW_TIME);
            break;
        case GREEN_LIGHT:
            sleep(GREEN_TIME);
            break;
    }

    pthread_mutex_unlock(&mutex);
}

// Traffic Light Controller Thread
void* traffic_light_controller(void* arg) {
    int light_state = RED_LIGHT;

    while (1) {
        change_light(&light_state);
    }

    return NULL;
}

int main() {
    // Create the traffic light controller thread
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, traffic_light_controller, NULL);

    // Wait for the thread to finish
    pthread_join(thread_id, NULL);

    return 0;
}