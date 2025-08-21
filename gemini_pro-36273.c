//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Smart home device struct
typedef struct {
    char *name;
    int state; // 0 = off, 1 = on
} device;

// List of smart home devices
device devices[] = {
    { "Light 1", 0 },
    { "Light 2", 0 },
    { "Fan", 0 },
    { "AC", 0 }
};

// Number of smart home devices
int num_devices = sizeof(devices) / sizeof(device);

// Function to print the list of smart home devices
void print_devices() {
    printf("Smart home devices:\n");
    for (int i = 0; i < num_devices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state ? "On" : "Off");
    }
}

// Function to change the state of a smart home device
void change_state(char *name, int state) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = state;
            printf("%s is now %s\n", devices[i].name, state ? "On" : "Off");
            return;
        }
    }

    printf("Device not found\n");
}

// Main function
int main() {
    // Print the list of smart home devices
    print_devices();

    // Change the state of a smart home device
    change_state("Light 1", 1);

    // Print the list of smart home devices again
    print_devices();

    return 0;
}