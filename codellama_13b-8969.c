//Code Llama-13B DATASET v1.0 Category: Smart home automation ; Style: paranoid
// A paranoid smart home automation program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of devices and their properties
#define NUM_DEVICES 5
#define DEV_NAME_LEN 10
#define DEV_STATE_LEN 5

// Define the device types
enum dev_type {
    LIGHT,
    THERMOSTAT,
    DOOR,
    WINDOW,
    CAMERA
};

// Define the device states
enum dev_state {
    ON,
    OFF
};

// Define the device structure
struct device {
    char name[DEV_NAME_LEN];
    enum dev_type type;
    enum dev_state state;
};

// Define the device list
struct device devices[NUM_DEVICES] = {
    {"Light 1", LIGHT, OFF},
    {"Thermostat", THERMOSTAT, ON},
    {"Door 1", DOOR, OFF},
    {"Window 1", WINDOW, OFF},
    {"Camera 1", CAMERA, OFF}
};

// Define the function to turn on a device
void turn_on_device(struct device *dev) {
    // Check if the device is already on
    if (dev->state == ON) {
        printf("Device %s is already on\n", dev->name);
        return;
    }

    // Turn on the device
    dev->state = ON;
    printf("Turned on device %s\n", dev->name);
}

// Define the function to turn off a device
void turn_off_device(struct device *dev) {
    // Check if the device is already off
    if (dev->state == OFF) {
        printf("Device %s is already off\n", dev->name);
        return;
    }

    // Turn off the device
    dev->state = OFF;
    printf("Turned off device %s\n", dev->name);
}

// Define the function to check the state of a device
void check_device_state(struct device *dev) {
    // Print the state of the device
    printf("Device %s is %s\n", dev->name, (dev->state == ON ? "on" : "off"));
}

// Define the function to check all devices
void check_all_devices() {
    // Iterate over all devices
    for (int i = 0; i < NUM_DEVICES; i++) {
        // Check the state of the device
        check_device_state(&devices[i]);
    }
}

int main() {
    // Turn on the light
    turn_on_device(&devices[0]);

    // Turn off the thermostat
    turn_off_device(&devices[1]);

    // Check the state of all devices
    check_all_devices();

    return 0;
}