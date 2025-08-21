//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define GREEN_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 2
#define RED_LIGHT_DURATION 5

// Define the states of the traffic light
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Structure to hold traffic light data
typedef struct {
    TrafficLightState state;
    sem_t semaphore;
} TrafficLight;

// Function to initialize the traffic light
void initTrafficLight(TrafficLight* light) {
    light->state = RED;
    sem_init(&light->semaphore, 0, 0);
}

// Function to print the current state of the traffic light
void printLightState(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
    }
}

// Function to change the state of the traffic light
void* changeTrafficLight(void* arg) {
    TrafficLight* light = (TrafficLight*)arg;

    while (1) {
        // Set to GREEN
        light->state = GREEN;
        printLightState(*light);
        sem_post(&light->semaphore);
        sleep(GREEN_LIGHT_DURATION);

        // Set to YELLOW
        light->state = YELLOW;
        printLightState(*light);
        sleep(YELLOW_LIGHT_DURATION);

        // Set to RED
        light->state = RED;
        printLightState(*light);
        sleep(RED_LIGHT_DURATION);
    }
    return NULL;
}

// Function to wait for the semaphore signal
void* carSimulation(void* arg) {
    TrafficLight* light = (TrafficLight*)arg;

    while (1) {
        sem_wait(&light->semaphore);
        if (light->state == GREEN) {
            printf("Cars are moving through the GREEN light!\n\n");
        } else if (light->state == YELLOW) {
            printf("Caution! Cars should prepare to stop at the YELLOW light!\n\n");
        } else if (light->state == RED) {
            printf("Cars must stop at the RED light!\n\n");
        }
        sleep(1);
    }
    return NULL;
}

int main() {
    TrafficLight trafficLight;
    pthread_t light_thread, car_thread;

    // Initialize the traffic light
    initTrafficLight(&trafficLight);

    // Create threads for the traffic light and car simulation
    pthread_create(&light_thread, NULL, changeTrafficLight, (void*)&trafficLight);
    pthread_create(&car_thread, NULL, carSimulation, (void*)&trafficLight);

    // Join threads (although they run infinitely, this part won't actually be reached)
    pthread_join(light_thread, NULL);
    pthread_join(car_thread, NULL);

    // Clean up semaphore
    sem_destroy(&trafficLight.semaphore);

    return 0;
}