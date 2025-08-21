//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define our smart home devices
typedef enum { LIGHT, THERMOSTAT, SPEAKER } device_type;

typedef struct {
    device_type type;
    char *name;
    int state; // 0 = off, 1 = on
} device;

// Create an array of devices
device devices[] = {
    { LIGHT, "Living Room Light", 0 },
    { THERMOSTAT, "Thermostat", 72 },
    { SPEAKER, "Kitchen Speaker", 0 },
};

// Function to turn a device on or off
void set_device_state(device *device, int state) {
    if (state == 0 || state == 1) {
        device->state = state;
    } else {
        printf("Invalid state: %d\n", state);
    }
}

// Function to print the status of all devices
void print_device_status() {
    for (int i = 0; i < 3; i++) {
        printf("%s: ", devices[i].name);
        if (devices[i].state == 0) {
            printf("Off\n");
        } else {
            printf("On\n");
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Turn on the living room light
    set_device_state(&devices[0], 1);

    // Set the thermostat to 70 degrees
    set_device_state(&devices[1], 70);

    // Turn on the kitchen speaker
    set_device_state(&devices[2], 1);

    // Print the status of all devices
    print_device_status();

    return 0;
}