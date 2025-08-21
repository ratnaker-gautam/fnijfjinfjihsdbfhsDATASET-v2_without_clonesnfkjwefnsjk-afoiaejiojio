//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define GREEN_DURATION 10   // duration for green light in seconds
#define YELLOW_DURATION 3   // duration for yellow light in seconds
#define RED_DURATION 7      // duration for red light in seconds

typedef enum { RED, YELLOW, GREEN } TrafficLightState;

TrafficLightState current_state = RED;
pthread_mutex_t state_mutex;

void *traffic_light_control(void *arg) {
    while (1) {
        // Green Light
        pthread_mutex_lock(&state_mutex);
        current_state = GREEN;
        printf("Traffic Light: GREEN\n");
        pthread_mutex_unlock(&state_mutex);
        sleep(GREEN_DURATION);

        // Yellow Light
        pthread_mutex_lock(&state_mutex);
        current_state = YELLOW;
        printf("Traffic Light: YELLOW\n");
        pthread_mutex_unlock(&state_mutex);
        sleep(YELLOW_DURATION);

        // Red Light
        pthread_mutex_lock(&state_mutex);
        current_state = RED;
        printf("Traffic Light: RED\n");
        pthread_mutex_unlock(&state_mutex);
        sleep(RED_DURATION);
    }
    return NULL;
}

void *traffic_light_monitor(void *arg) {
    while (1) {
        pthread_mutex_lock(&state_mutex);
        switch (current_state) {
            case RED:
                printf("Monitor: The light is RED, vehicles must stop.\n");
                break;
            case YELLOW:
                printf("Monitor: The light is YELLOW, prepare to stop.\n");
                break;
            case GREEN:
                printf("Monitor: The light is GREEN, vehicles can go.\n");
                break;
        }
        pthread_mutex_unlock(&state_mutex);
        sleep(2); // Check the state every 2 seconds
    }
    return NULL;
}

int main() {
    pthread_t light_thread, monitor_thread;

    // Initialize the mutex
    if (pthread_mutex_init(&state_mutex, NULL) != 0) {
        printf("Mutex initialization failed!\n");
        return -1;
    }

    // Create the traffic light control thread
    if (pthread_create(&light_thread, NULL, traffic_light_control, NULL)) {
        printf("Could not create traffic light control thread\n");
        return -1;
    }

    // Create the traffic light monitor thread
    if (pthread_create(&monitor_thread, NULL, traffic_light_monitor, NULL)) {
        printf("Could not create traffic light monitor thread\n");
        return -1;
    }

    // Wait for threads to finish (they won’t in this infinite loop example)
    pthread_join(light_thread, NULL);
    pthread_join(monitor_thread, NULL);

    // Destroy mutex
    pthread_mutex_destroy(&state_mutex);
    return 0;
}