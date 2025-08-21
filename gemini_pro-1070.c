//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

// Defines for cyberpunk style
#define CYBERPUNK_GREEN "\033[32m"
#define CYBERPUNK_RED "\033[31m"
#define CYBERPUNK_BLUE "\033[34m"
#define CYBERPUNK_YELLOW "\033[33m"
#define CYBERPUNK_RESET "\033[0m"

// Simulated smart home devices
typedef struct {
    char *name;
    bool state;
} smart_device;

// List of smart devices
smart_device devices[] = {
    { "Light 1", false },
    { "Light 2", false },
    { "Fan", false },
    { "Heater", false },
    { "Door lock", false }
};

// Function to print a list of smart devices
void print_devices() {
    printf(CYBERPUNK_YELLOW "Available devices:\n" CYBERPUNK_RESET);
    for (int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        printf("  - %s\n", devices[i].name);
    }
}

// Function to get the state of a smart device
bool get_device_state(char *name) {
    for (int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        if (strcmp(devices[i].name, name) == 0) {
            return devices[i].state;
        }
    }

    return false;
}

// Function to set the state of a smart device
void set_device_state(char *name, bool state) {
    for (int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = state;
            return;
        }
    }
}

// Function to simulate the smart home system
void smart_home_system() {
    // Seed the random number generator
    srand(time(NULL));

    // Randomly turn on and off some devices
    for (int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        if (rand() % 2 == 0) {
            set_device_state(devices[i].name, true);
        } else {
            set_device_state(devices[i].name, false);
        }
    }

    // Print the status of the smart home system
    printf(CYBERPUNK_GREEN "\nSmart home system status:\n" CYBERPUNK_RESET);
    for (int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        printf("  - %s: %s\n", devices[i].name, get_device_state(devices[i].name) ? "On" : "Off");
    }
}

// Main function
int main() {
    // Print a welcome message
    printf(CYBERPUNK_BLUE "\nWelcome to the Cyberpunk Smart Home System!\n" CYBERPUNK_RESET);

    // Print a list of smart devices
    print_devices();

    // Simulate the smart home system
    smart_home_system();

    return 0;
}