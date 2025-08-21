//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

// Define the different types of devices that can be controlled
typedef enum {
    DEVICE_TYPE_LIGHT,
    DEVICE_TYPE_FAN,
    DEVICE_TYPE_THERMOSTAT
} device_type_t;

// Define the structure of a device
typedef struct {
    char *name;
    device_type_t type;
    int state;
} device_t;

// Define the array of devices
device_t devices[MAX_DEVICES];

// Initialize the array of devices
void init_devices() {
    // Add a light to the array of devices
    devices[0].name = "Kitchen Light";
    devices[0].type = DEVICE_TYPE_LIGHT;
    devices[0].state = 0;

    // Add a fan to the array of devices
    devices[1].name = "Living Room Fan";
    devices[1].type = DEVICE_TYPE_FAN;
    devices[1].state = 0;

    // Add a thermostat to the array of devices
    devices[2].name = "Thermostat";
    devices[2].type = DEVICE_TYPE_THERMOSTAT;
    devices[2].state = 72;
}

// Print the status of all devices
void print_devices() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s: ", devices[i].name);
        switch (devices[i].type) {
            case DEVICE_TYPE_LIGHT:
                printf("Light is %s\n", devices[i].state ? "on" : "off");
                break;
            case DEVICE_TYPE_FAN:
                printf("Fan is %s\n", devices[i].state ? "on" : "off");
                break;
            case DEVICE_TYPE_THERMOSTAT:
                printf("Thermostat is set to %d degrees Fahrenheit\n", devices[i].state);
                break;
        }
    }
}

// Turn a device on or off
void toggle_device(char *name) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(name, devices[i].name) == 0) {
            devices[i].state = !devices[i].state;
            printf("%s is now %s\n", name, devices[i].state ? "on" : "off");
            return;
        }
    }

    printf("Device not found\n");
}

// Set the thermostat to a new temperature
void set_thermostat(char *name, int temperature) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(name, devices[i].name) == 0) {
            if (devices[i].type != DEVICE_TYPE_THERMOSTAT) {
                printf("Device is not a thermostat\n");
                return;
            }

            devices[i].state = temperature;
            printf("Thermostat is now set to %d degrees Fahrenheit\n", temperature);
            return;
        }
    }

    printf("Device not found\n");
}

// Main function
int main() {
    // Initialize the array of devices
    init_devices();

    // Print the status of all devices
    print_devices();

    // Turn on the kitchen light
    toggle_device("Kitchen Light");

    // Turn on the living room fan
    toggle_device("Living Room Fan");

    // Set the thermostat to 75 degrees Fahrenheit
    set_thermostat("Thermostat", 75);

    // Print the status of all devices
    print_devices();

    return 0;
}