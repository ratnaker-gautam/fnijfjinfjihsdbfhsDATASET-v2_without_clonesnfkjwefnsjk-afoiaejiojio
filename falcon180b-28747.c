//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

// Define the structure for each device
typedef struct {
    char name[50];
    int status;
} device_t;

// Define the global array of devices
device_t devices[MAX_DEVICES];

// Define the function to turn a device on
void turn_on(int index) {
    printf("Turning on device %s...\n", devices[index].name);
    devices[index].status = 1;
}

// Define the function to turn a device off
void turn_off(int index) {
    printf("Turning off device %s...\n", devices[index].name);
    devices[index].status = 0;
}

// Define the function to toggle a device
void toggle(int index) {
    if (devices[index].status == 0) {
        turn_on(index);
    } else {
        turn_off(index);
    }
}

// Define the function to print the status of all devices
void print_status() {
    printf("\nDevice Status:\n");
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].status? "On" : "Off");
    }
}

// Define the main function
int main() {
    // Initialize all devices to be off
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].status = 0;
        strcpy(devices[i].name, "Device ");
        int len = strlen(devices[i].name);
        devices[i].name[len] = '1' + i;
    }

    // Simulate user input
    turn_on(0);
    turn_off(1);
    toggle(2);

    // Print the status of all devices
    print_status();

    return 0;
}