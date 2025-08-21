//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the smart home devices
struct device {
    char *name;
    char *type;
    int state;
};

// Create an array of smart home devices
struct device devices[] = {
    {"Light 1", "light", 0},
    {"Light 2", "light", 0},
    {"Outlet 1", "outlet", 0},
    {"Outlet 2", "outlet", 0},
    {"Thermostat", "thermostat", 0},
    {"Doorbell", "doorbell", 0}
};

// Define the smart home actions
enum action {
    TURN_ON,
    TURN_OFF,
    SET_TEMPERATURE,
    CHECK_STATUS
};

// Create a function to print the status of the smart home devices
void print_status() {
    for (int i = 0; i < 6; i++) {
        printf("%s: ", devices[i].name);
        switch (devices[i].state) {
            case 0:
                printf("Off\n");
                break;
            case 1:
                printf("On\n");
                break;
            case 2:
                printf("Set to %d degrees\n", devices[i].state);
                break;
            case 3:
                printf("Motion detected\n");
                break;
        }
    }
}

// Create a function to handle the smart home actions
void handle_action(enum action action, char *device_name, char *value) {
    for (int i = 0; i < 6; i++) {
        if (strcmp(devices[i].name, device_name) == 0) {
            switch (action) {
                case TURN_ON:
                    devices[i].state = 1;
                    break;
                case TURN_OFF:
                    devices[i].state = 0;
                    break;
                case SET_TEMPERATURE:
                    devices[i].state = atoi(value);
                    break;
                case CHECK_STATUS:
                    print_status();
                    break;
            }
        }
    }
}

// Create a function to simulate the smart home devices
void simulate_devices() {
    // Simulate the doorbell being pressed
    devices[5].state = 3;

    // Simulate the thermostat being set to 72 degrees
    devices[4].state = 72;

    // Simulate the lights being turned on
    devices[0].state = 1;
    devices[1].state = 1;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the smart home devices
    simulate_devices();

    // Print the status of the smart home devices
    print_status();

    // Handle a smart home action
    handle_action(TURN_OFF, "Light 1", NULL);

    // Print the status of the smart home devices
    print_status();

    return 0;
}