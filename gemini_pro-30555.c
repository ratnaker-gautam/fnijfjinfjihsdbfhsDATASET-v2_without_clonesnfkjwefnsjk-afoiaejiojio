//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

// Define the types of devices that can be controlled
typedef enum {
    LIGHT,
    FAN,
    AC,
    TV
} device_type;

// Define the states of a device
typedef enum {
    ON,
    OFF
} device_state;

// Define a device structure
typedef struct {
    char name[20];
    device_type type;
    device_state state;
} device;

// Create an array of devices
device devices[MAX_DEVICES];

// Initialize the devices array
void init_devices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].type = LIGHT;
    devices[0].state = OFF;

    strcpy(devices[1].name, "Living Room Fan");
    devices[1].type = FAN;
    devices[1].state = OFF;

    strcpy(devices[2].name, "Living Room AC");
    devices[2].type = AC;
    devices[2].state = OFF;

    strcpy(devices[3].name, "Living Room TV");
    devices[3].type = TV;
    devices[3].state = OFF;
}

// Turn on a device
void turn_on(device *device) {
    device->state = ON;
    printf("%s turned on.\n", device->name);
}

// Turn off a device
void turn_off(device *device) {
    device->state = OFF;
    printf("%s turned off.\n", device->name);
}

// Toggle the state of a device
void toggle(device *device) {
    device->state = (device->state == ON) ? OFF : ON;
    printf("%s %s.\n", device->name, (device->state == ON) ? "turned on" : "turned off");
}

// Print the status of a device
void print_status(device *device) {
    printf("%s is %s.\n", device->name, (device->state == ON) ? "on" : "off");
}

// Print the status of all devices
void print_all_status() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        print_status(&devices[i]);
    }
}

// Main function
int main() {
    // Initialize the devices
    init_devices();

    // Get the user input
    char command[20];
    char device_name[20];
    while (1) {
        printf("Enter a command (on, off, toggle, status, all, exit): ");
        scanf("%s", command);

        if (strcmp(command, "on") == 0) {
            printf("Enter device name: ");
            scanf("%s", device_name);
            for (int i = 0; i < MAX_DEVICES; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    turn_on(&devices[i]);
                    break;
                }
            }
        } else if (strcmp(command, "off") == 0) {
            printf("Enter device name: ");
            scanf("%s", device_name);
            for (int i = 0; i < MAX_DEVICES; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    turn_off(&devices[i]);
                    break;
                }
            }
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter device name: ");
            scanf("%s", device_name);
            for (int i = 0; i < MAX_DEVICES; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    toggle(&devices[i]);
                    break;
                }
            }
        } else if (strcmp(command, "status") == 0) {
            printf("Enter device name: ");
            scanf("%s", device_name);
            for (int i = 0; i < MAX_DEVICES; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    print_status(&devices[i]);
                    break;
                }
            }
        } else if (strcmp(command, "all") == 0) {
            print_all_status();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}