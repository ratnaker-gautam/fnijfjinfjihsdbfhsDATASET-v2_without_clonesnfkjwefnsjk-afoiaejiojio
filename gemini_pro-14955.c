//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <pthread.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct device {
    char name[32];
    bool state;
    int type; // 0: light, 1: thermostat, 2: door
} device_t;

device_t devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name, bool state, int type) {
    if (num_devices < MAX_DEVICES) {
        strcpy(devices[num_devices].name, name);
        devices[num_devices].state = state;
        devices[num_devices].type = type;
        num_devices++;
    }
}

void print_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state ? "on" : "off");
    }
}

void toggle_device(char *name) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = !devices[i].state;
            break;
        }
    }
}

void *sensor_thread(void *arg) {
    while (true) {
        // Simulate a sensor event
        int device_idx = rand() % num_devices;
        if (devices[device_idx].type == 2) {
            // Door sensor
            devices[device_idx].state = !devices[device_idx].state;
            printf("%s: %s\n", devices[device_idx].name, devices[device_idx].state ? "open" : "closed");
        }
        sleep(1);
    }
    return NULL;
}

int main() {
    // Initialize the smart home system
    add_device("Light 1", false, 0);
    add_device("Light 2", true, 0);
    add_device("Thermostat 1", true, 1);
    add_device("Door 1", false, 2);

    // Start a thread to simulate sensor events
    pthread_t sensor_thread_id;
    pthread_create(&sensor_thread_id, NULL, sensor_thread, NULL);

    // Main loop
    while (true) {
        // Print the current state of the devices
        print_devices();

        // Check for user input
        char input[128];
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Parse the user input
        char *command = strtok(input, " ");
        if (strcmp(command, "toggle") == 0) {
            char *name = strtok(NULL, " ");
            toggle_device(name);
        } else if (strcmp(command, "quit") == 0) {
            break;
        }
    }

    // Cleanup
    pthread_join(sensor_thread_id, NULL);

    return 0;
}