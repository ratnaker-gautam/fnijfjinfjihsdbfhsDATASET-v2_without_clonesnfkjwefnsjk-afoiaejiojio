//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of devices
#define MAX_DEVICES 10

// Define the structure for each device
typedef struct {
    char name[50];
    int status;
} Device;

// Initialize all devices to off
void initDevices(Device *devices) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        strcpy(devices[i].name, "Device ");
        sprintf(&devices[i].name[7], "%d", i + 1);
        devices[i].status = 0;
    }
}

// Print the current status of all devices
void printDeviceStatus(Device *devices) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].status? "On" : "Off");
    }
}

// Toggle the status of a device
void toggleDevice(Device *devices, int index) {
    devices[index].status =!devices[index].status;
}

// Turn on all devices
void turnOnAll(Device *devices) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].status = 1;
    }
}

// Turn off all devices
void turnOffAll(Device *devices) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].status = 0;
    }
}

int main() {
    // Initialize all devices
    Device devices[MAX_DEVICES];
    initDevices(devices);

    // Print the initial status of all devices
    printf("Initial status:\n");
    printDeviceStatus(devices);

    // Turn on all devices
    turnOnAll(devices);
    printf("\nAll devices turned on:\n");
    printDeviceStatus(devices);

    // Turn off device 3
    toggleDevice(devices, 2);
    printf("\nDevice 3 turned off:\n");
    printDeviceStatus(devices);

    // Turn off all devices
    turnOffAll(devices);
    printf("\nAll devices turned off:\n");
    printDeviceStatus(devices);

    return 0;
}