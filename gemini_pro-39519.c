//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the device types
#define TYPE_LIGHT 1
#define TYPE_TEMPERATURE 2
#define TYPE_MOTION 3

// Define the device actions
#define ACTION_ON 1
#define ACTION_OFF 2
#define ACTION_SET 3

// Define the device states
#define STATE_ON 1
#define STATE_OFF 2
#define STATE_ACTIVE 3
#define STATE_INACTIVE 4

// Create a struct to represent a device
typedef struct device {
    int type;
    int id;
    char *name;
    int state;
    int value;
} device;

// Create an array of devices
device devices[] = {
    { TYPE_LIGHT, 1, "Living Room Light", STATE_OFF, 0 },
    { TYPE_TEMPERATURE, 2, "Living Room Temperature", STATE_INACTIVE, 22 },
    { TYPE_MOTION, 3, "Front Door Motion Sensor", STATE_INACTIVE, 0 }
};

// Create a function to print the status of a device
void print_device_status(device *d) {
    printf("Device: %s\n", d->name);
    printf("Type: ");
    switch (d->type) {
        case TYPE_LIGHT:
            printf("Light\n");
            break;
        case TYPE_TEMPERATURE:
            printf("Temperature\n");
            break;
        case TYPE_MOTION:
            printf("Motion\n");
            break;
    }
    printf("State: ");
    switch (d->state) {
        case STATE_ON:
            printf("On\n");
            break;
        case STATE_OFF:
            printf("Off\n");
            break;
        case STATE_ACTIVE:
            printf("Active\n");
            break;
        case STATE_INACTIVE:
            printf("Inactive\n");
            break;
    }
    printf("Value: %d\n", d->value);
    printf("\n");
}

// Create a function to handle a device action
void handle_device_action(device *d, int action, int value) {
    switch (action) {
        case ACTION_ON:
            d->state = STATE_ON;
            break;
        case ACTION_OFF:
            d->state = STATE_OFF;
            break;
        case ACTION_SET:
            d->value = value;
            break;
    }
}

// Create a function to simulate a device event
void simulate_device_event(device *d) {
    switch (d->type) {
        case TYPE_LIGHT:
            // Simulate a light being turned on or off
            d->state = (d->state == STATE_ON) ? STATE_OFF : STATE_ON;
            break;
        case TYPE_TEMPERATURE:
            // Simulate a temperature change
            d->value += (rand() % 10) - 5;
            break;
        case TYPE_MOTION:
            // Simulate motion being detected or not detected
            d->state = (d->state == STATE_ACTIVE) ? STATE_INACTIVE : STATE_ACTIVE;
            break;
    }
}

// Create a main function to run the smart home automation program
int main() {
    // Print the initial status of all devices
    for (int i = 0; i < 3; i++) {
        print_device_status(&devices[i]);
    }

    // Simulate a series of device events
    for (int i = 0; i < 10; i++) {
        // Pick a random device
        int device_index = rand() % 3;

        // Simulate a random event for the device
        simulate_device_event(&devices[device_index]);

        // Print the updated status of the device
        print_device_status(&devices[device_index]);
    }

    return 0;
}