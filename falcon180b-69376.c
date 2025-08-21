//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

// Define the structure for a device
typedef struct {
    char name[50];
    int state;
} device_t;

// Function to initialize all devices to the off state
void init_devices(device_t devices[MAX_DEVICES]) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        strcpy(devices[i].name, "Device ");
        sprintf(&devices[i].name[7], "%d", i + 1);
        devices[i].state = 0;
    }
}

// Function to turn on a device
void turn_on(device_t devices[MAX_DEVICES], int index) {
    devices[index].state = 1;
}

// Function to turn off a device
void turn_off(device_t devices[MAX_DEVICES], int index) {
    devices[index].state = 0;
}

// Function to toggle a device
void toggle(device_t devices[MAX_DEVICES], int index) {
    devices[index].state = (devices[index].state + 1) % 2;
}

// Function to print the current state of all devices
void print_devices(device_t devices[MAX_DEVICES]) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state? "On" : "Off");
    }
}

int main() {
    // Initialize devices
    device_t devices[MAX_DEVICES];
    init_devices(devices);

    // Example usage
    turn_on(devices, 0);
    turn_off(devices, 1);
    toggle(devices, 2);

    // Print current state
    print_devices(devices);

    return 0;
}