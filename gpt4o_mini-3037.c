//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_LIGHTS 3
#define TEMP_STEP 2

volatile int thermostat_temp = 22; // Default thermostat temperature
pthread_mutex_t temp_mutex;

typedef struct {
    int id;
    int state; // 0: off, 1: on
} Light;

Light lights[NUM_LIGHTS];

void* control_light(void* arg) {
    Light* light = (Light*)arg;
    while (1) {
        sleep(rand() % 5 + 1); // Random delay before changing state
        light->state = !light->state; // Toggle state
        printf("Light %d is now %s\n", light->id, light->state ? "ON" : "OFF");
    }
}

void* control_thermostat(void* arg) {
    while (1) {
        sleep(3); // Change temperature every 3 seconds
        pthread_mutex_lock(&temp_mutex);
        thermostat_temp += (rand() % 2 == 0) ? TEMP_STEP : -TEMP_STEP; // Randomly increase/decrease temp
        printf("Thermostat adjusted to %d degrees\n", thermostat_temp);
        pthread_mutex_unlock(&temp_mutex);
    }
}

void* control_door_lock(void* arg) {
    int door_state = 0; // 0: unlocked, 1: locked
    while (1) {
        sleep(4); // Change lock state every 4 seconds
        door_state = !door_state; // Toggle lock state
        printf("Door is now %s\n", door_state ? "LOCKED" : "UNLOCKED");
    }
}

int main() {
    pthread_t light_threads[NUM_LIGHTS];
    pthread_t thermostat_thread, door_lock_thread;

    // Initialize mutex
    if (pthread_mutex_init(&temp_mutex, NULL) != 0) {
        fprintf(stderr, "Mutex initialization failed\n");
        return 1;
    }

    // Create light threads
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i + 1;
        lights[i].state = 0; // Start with lights off
        if (pthread_create(&light_threads[i], NULL, control_light, &lights[i]) != 0) {
            fprintf(stderr, "Error creating light thread %d\n", i);
            return 1;
        }
    }

    // Create thermostat thread
    if (pthread_create(&thermostat_thread, NULL, control_thermostat, NULL) != 0) {
        fprintf(stderr, "Error creating thermostat thread\n");
        return 1;
    }

    // Create door lock thread
    if (pthread_create(&door_lock_thread, NULL, control_door_lock, NULL) != 0) {
        fprintf(stderr, "Error creating door lock thread\n");
        return 1;
    }

    // Wait for threads to finish (they won't, in this example)
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(light_threads[i], NULL);
    }
    pthread_join(thermostat_thread, NULL);
    pthread_join(door_lock_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&temp_mutex);
    return 0;
}