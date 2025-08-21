//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the device types
#define LIGHT 1
#define FAN 2
#define AC 3

// Define the device states
#define ON 1
#define OFF 0

// Define the maximum number of devices
#define MAX_DEVICES 10

// Create a structure to represent a device
typedef struct device {
    int type;
    int state;
    char name[20];
} device;

// Create an array of devices
device devices[MAX_DEVICES];

// Initialize the devices
void init_devices() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].type = 0;
        devices[i].state = OFF;
        strcpy(devices[i].name, "");
    }
}

// Add a device
void add_device(int type, int state, char *name) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].type == 0) {
            devices[i].type = type;
            devices[i].state = state;
            strcpy(devices[i].name, name);
            break;
        }
    }
}

// Get the device by name
device *get_device_by_name(char *name) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            return &devices[i];
        }
    }
    return NULL;
}

// Turn on a device
void turn_on_device(char *name) {
    device *device = get_device_by_name(name);
    if (device != NULL) {
        device->state = ON;
        printf("%s turned on!\n", device->name);
    } else {
        printf("Device not found!\n");
    }
}

// Turn off a device
void turn_off_device(char *name) {
    device *device = get_device_by_name(name);
    if (device != NULL) {
        device->state = OFF;
        printf("%s turned off!\n", device->name);
    } else {
        printf("Device not found!\n");
    }
}

// Get the status of a device
void get_device_status(char *name) {
    device *device = get_device_by_name(name);
    if (device != NULL) {
        if (device->state == ON) {
            printf("%s is on.\n", device->name);
        } else {
            printf("%s is off.\n", device->name);
        }
    } else {
        printf("Device not found!\n");
    }
}

// Main function
int main() {
    // Initialize the devices
    init_devices();

    // Add some devices
    add_device(LIGHT, ON, "Living Room Light");
    add_device(FAN, OFF, "Bedroom Fan");
    add_device(AC, OFF, "Master Bedroom AC");

    // Turn on the living room light
    turn_on_device("Living Room Light");

    // Turn off the bedroom fan
    turn_off_device("Bedroom Fan");

    // Get the status of the master bedroom AC
    get_device_status("Master Bedroom AC");

    return 0;
}