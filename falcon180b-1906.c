//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

// Define the structure for each device
typedef struct {
    char name[50];
    int status;
    int power;
} Device;

// Initialize the devices
Device devices[MAX_DEVICES] = {
    {"Living Room Light", 0, 0},
    {"Bedroom Light", 0, 0},
    {"Kitchen Light", 0, 0},
    {"TV", 0, 0},
    {"Air Conditioner", 0, 0},
    {"Fan", 0, 0},
    {"Coffee Maker", 0, 0},
    {"Door Lock", 0, 0},
    {"Garage Door", 0, 0},
    {"Alarm System", 0, 0}
};

// Function to turn a device on
void turnOn(int index) {
    devices[index].status = 1;
    printf("%s turned on.\n", devices[index].name);
}

// Function to turn a device off
void turnOff(int index) {
    devices[index].status = 0;
    printf("%s turned off.\n", devices[index].name);
}

// Function to toggle a device
void toggle(int index) {
    if (devices[index].status == 0) {
        turnOn(index);
    } else {
        turnOff(index);
    }
}

// Function to set the power level of a device
void setPower(int index, int power) {
    if (power >= 0 && power <= 100) {
        devices[index].power = power;
        printf("%s power set to %d%%.\n", devices[index].name, devices[index].power);
    } else {
        printf("Invalid power level.\n");
    }
}

// Function to display the status of all devices
void displayStatus() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %s, Power: %d%%\n", devices[i].name, devices[i].status? "On" : "Off", devices[i].power);
    }
}

// Main function
int main() {
    // Initialize the devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s initialized.\n", devices[i].name);
    }

    // Example usage
    turnOn(0);
    turnOff(1);
    toggle(2);
    setPower(3, 50);
    displayStatus();

    return 0;
}