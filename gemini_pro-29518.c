//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Define the smart home devices
struct device {
    char *name;
    int state; // 0 = off, 1 = on
    pthread_t thread;
};

struct device devices[] = {
    { "Light 1", 0 },
    { "Light 2", 0 },
    { "Light 3", 0 },
    { "Fan 1", 0 },
    { "Fan 2", 0 }
};

// Define the smart home commands
enum command {
    TURN_ON,
    TURN_OFF,
    TOGGLE
};

// Define the smart home events
enum event {
    MOTION_DETECTED,
    DOOR_OPENED,
    WINDOW_OPENED
};

// Create a mutex to protect the devices array
pthread_mutex_t devices_mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a condition variable to wait for events
pthread_cond_t event_cond = PTHREAD_COND_INITIALIZER;

// Create a thread to listen for events
void *event_listener(void *arg) {
    while (1) {
        // Wait for an event to occur
        pthread_mutex_lock(&devices_mutex);
        pthread_cond_wait(&event_cond, &devices_mutex);
        pthread_mutex_unlock(&devices_mutex);

        // Handle the event
        switch (rand() % 3) {
            case MOTION_DETECTED:
                printf("Motion detected!\n");
                break;
            case DOOR_OPENED:
                printf("Door opened!\n");
                break;
            case WINDOW_OPENED:
                printf("Window opened!\n");
                break;
        }
    }

    return NULL;
}

// Create a thread to control the smart home devices
void *device_controller(void *arg) {
    struct device *device = (struct device *)arg;

    while (1) {
        // Wait for a command
        pthread_mutex_lock(&devices_mutex);
        pthread_cond_wait(&event_cond, &devices_mutex);
        pthread_mutex_unlock(&devices_mutex);

        // Handle the command
        switch (rand() % 3) {
            case TURN_ON:
                printf("Turning on %s\n", device->name);
                device->state = 1;
                break;
            case TURN_OFF:
                printf("Turning off %s\n", device->name);
                device->state = 0;
                break;
            case TOGGLE:
                printf("Toggling %s\n", device->name);
                device->state = !device->state;
                break;
        }
    }

    return NULL;
}

int main() {
    // Create the event listener thread
    pthread_t event_listener_thread;
    pthread_create(&event_listener_thread, NULL, event_listener, NULL);

    // Create the device controller threads
    for (int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        pthread_create(&devices[i].thread, NULL, device_controller, &devices[i]);
    }

    // Join the threads
    pthread_join(event_listener_thread, NULL);
    for (int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        pthread_join(devices[i].thread, NULL);
    }

    return 0;
}