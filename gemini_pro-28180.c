//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a smart home device
typedef struct {
    char *name;
    int type; // 0 for light, 1 for thermostat, 2 for door lock
    int state; // 0 for off, 1 for on
} device;

// Array of smart home devices
device devices[] = {
    {"Living Room Light", 0, 0},
    {"Kitchen Light", 0, 0},
    {"Bedroom Light", 0, 0},
    {"Thermostat", 1, 20},
    {"Front Door Lock", 2, 1}
};

// Function to print the current state of all smart home devices
void print_devices() {
    for (int i = 0; i < 5; i++) {
        printf("%s: ", devices[i].name);
        switch (devices[i].type) {
            case 0:
                printf("Light");
                break;
            case 1:
                printf("Thermostat");
                break;
            case 2:
                printf("Door Lock");
                break;
        }
        printf(" - ");
        switch (devices[i].state) {
            case 0:
                printf("Off");
                break;
            case 1:
                printf("On");
                break;
        }
        printf("\n");
    }
}

// Function to turn a smart home device on or off
void toggle_device(char *name) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(name, devices[i].name) == 0) {
            devices[i].state = !devices[i].state;
            break;
        }
    }
}

// Function to set the thermostat temperature
void set_thermostat(int temperature) {
    for (int i = 0; i < 5; i++) {
        if (devices[i].type == 1) {
            devices[i].state = temperature;
            break;
        }
    }
}

// Function to lock or unlock the front door lock
void toggle_door_lock(int lock) {
    for (int i = 0; i < 5; i++) {
        if (devices[i].type == 2) {
            devices[i].state = lock;
            break;
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print the initial state of all smart home devices
    printf("Initial state of smart home devices:\n");
    print_devices();

    // Simulate a user interacting with the smart home system
    while (1) {
        // Get a random command from the user
        int command = rand() % 5;

        // Execute the command
        switch (command) {
            case 0:
                printf("Turning on Living Room Light.\n");
                toggle_device("Living Room Light");
                break;
            case 1:
                printf("Turning off Kitchen Light.\n");
                toggle_device("Kitchen Light");
                break;
            case 2:
                printf("Setting thermostat to 22 degrees.\n");
                set_thermostat(22);
                break;
            case 3:
                printf("Locking front door.\n");
                toggle_door_lock(1);
                break;
            case 4:
                printf("Unlocking front door.\n");
                toggle_door_lock(0);
                break;
        }

        // Print the new state of all smart home devices
        printf("New state of smart home devices:\n");
        print_devices();
    }

    return 0;
}