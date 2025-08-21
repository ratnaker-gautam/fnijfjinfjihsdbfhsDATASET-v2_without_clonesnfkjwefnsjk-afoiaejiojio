//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of devices
#define MAX_DEVICES 10

// Define the device structure
typedef struct {
    char name[20];
    bool status;
    int pin;
} device_t;

// Initialize the device array
device_t devices[MAX_DEVICES];

// Initialize the number of devices
int num_devices = 0;

// Function to add a new device
void add_device(char* name, int pin) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached!\n");
        return;
    }
    strcpy(devices[num_devices].name, name);
    devices[num_devices].pin = pin;
    devices[num_devices].status = false;
    num_devices++;
    printf("Device added: %s\n", name);
}

// Function to toggle a device
void toggle_device(int index) {
    if (index >= 0 && index < num_devices) {
        devices[index].status =!devices[index].status;
        if (devices[index].status) {
            printf("Device turned on: %s\n", devices[index].name);
        } else {
            printf("Device turned off: %s\n", devices[index].name);
        }
    } else {
        printf("Invalid device index!\n");
    }
}

// Function to loop through all devices and toggle their status
void loop_devices() {
    for (int i = 0; i < num_devices; i++) {
        toggle_device(i);
    }
}

int main() {
    // Add some devices
    add_device("Living Room Lamp", 2);
    add_device("Bedroom Fan", 3);
    add_device("Kitchen Light", 4);

    // Loop through all devices and toggle their status
    loop_devices();

    return 0;
}