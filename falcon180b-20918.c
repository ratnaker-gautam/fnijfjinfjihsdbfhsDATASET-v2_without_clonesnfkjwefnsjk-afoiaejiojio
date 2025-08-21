//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

// Define the structure for each device
typedef struct {
    char name[30];
    bool isOn;
} device_t;

// Initialize an array of devices
device_t devices[MAX_DEVICES];

// Initialize the number of devices to zero
int numDevices = 0;

// Function to add a new device to the array
void addDevice(char* name) {
    if (numDevices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }
    strcpy(devices[numDevices].name, name);
    devices[numDevices].isOn = false;
    numDevices++;
}

// Function to turn on a device
void turnOnDevice(int index) {
    if (index < 0 || index >= numDevices) {
        printf("Error: Invalid device index.\n");
        return;
    }
    devices[index].isOn = true;
}

// Function to turn off a device
void turnOffDevice(int index) {
    if (index < 0 || index >= numDevices) {
        printf("Error: Invalid device index.\n");
        return;
    }
    devices[index].isOn = false;
}

// Function to toggle a device
void toggleDevice(int index) {
    if (index < 0 || index >= numDevices) {
        printf("Error: Invalid device index.\n");
        return;
    }
    devices[index].isOn =!devices[index].isOn;
}

// Function to display the status of all devices
void displayDeviceStatus() {
    printf("Device Status:\n");
    for (int i = 0; i < numDevices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].isOn? "On" : "Off");
    }
}

// Main function
int main() {
    // Initialize the devices array
    numDevices = 0;
    addDevice("Living Room Lamp");
    addDevice("Bedroom Lamp");
    addDevice("Kitchen Light");

    // Display the initial device status
    displayDeviceStatus();

    // Turn on the living room lamp
    turnOnDevice(0);

    // Display the updated device status
    displayDeviceStatus();

    // Toggle the bedroom lamp
    toggleDevice(1);

    // Display the updated device status
    displayDeviceStatus();

    // Turn off the kitchen light
    turnOffDevice(2);

    // Display the updated device status
    displayDeviceStatus();

    return 0;
}