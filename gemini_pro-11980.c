//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

// Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

// Define the maximum length of device names
#define MAX_DEVICE_NAME_LENGTH 32

// Define the different device types that can be controlled
enum device_type {
    DEVICE_TYPE_LIGHT,
    DEVICE_TYPE_FAN,
    DEVICE_TYPE_THERMOSTAT
};

// Define the different device states
enum device_state {
    DEVICE_STATE_OFF,
    DEVICE_STATE_ON
};

// Define the structure of a device
struct device {
    char name[MAX_DEVICE_NAME_LENGTH];
    enum device_type type;
    enum device_state state;
};

// Declare the array of devices
struct device devices[MAX_DEVICES];

// Define the function to initialize the devices
void initialize_devices() {
    // Initialize the devices to their default values
    for (int i = 0; i < MAX_DEVICES; i++) {
        strcpy(devices[i].name, "");
        devices[i].type = DEVICE_TYPE_LIGHT;
        devices[i].state = DEVICE_STATE_OFF;
    }
}

// Define the function to add a device
void add_device(char *name, enum device_type type, enum device_state state) {
    // Find the first empty slot in the devices array
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (strlen(devices[i].name) == 0) {
            break;
        }
    }

    // If there is no empty slot, print an error message and return
    if (i == MAX_DEVICES) {
        printf("Error: No more devices can be added.\n");
        return;
    }

    // Copy the device name, type, and state to the devices array
    strcpy(devices[i].name, name);
    devices[i].type = type;
    devices[i].state = state;
}

// Define the function to remove a device
void remove_device(char *name) {
    // Find the device with the specified name
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            break;
        }
    }

    // If the device was not found, print an error message and return
    if (i == MAX_DEVICES) {
        printf("Error: No device with the specified name was found.\n");
        return;
    }

    // Clear the device name, type, and state
    strcpy(devices[i].name, "");
    devices[i].type = DEVICE_TYPE_LIGHT;
    devices[i].state = DEVICE_STATE_OFF;
}

// Define the function to get the device state
enum device_state get_device_state(char *name) {
    // Find the device with the specified name
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            break;
        }
    }

    // If the device was not found, print an error message and return
    if (i == MAX_DEVICES) {
        printf("Error: No device with the specified name was found.\n");
        return DEVICE_STATE_OFF;
    }

    // Return the device state
    return devices[i].state;
}

// Define the function to set the device state
void set_device_state(char *name, enum device_state state) {
    // Find the device with the specified name
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            break;
        }
    }

    // If the device was not found, print an error message and return
    if (i == MAX_DEVICES) {
        printf("Error: No device with the specified name was found.\n");
        return;
    }

    // Set the device state
    devices[i].state = state;
}

// Define the function to print the devices
void print_devices() {
    // Print the header
    printf("Devices:\n");

    // Print the devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (strlen(devices[i].name) > 0) {
            printf("  %s (%s, %s)\n", devices[i].name,
                   devices[i].type == DEVICE_TYPE_LIGHT ? "Light" :
                   devices[i].type == DEVICE_TYPE_FAN ? "Fan" : "Thermostat",
                   devices[i].state == DEVICE_STATE_OFF ? "Off" : "On");
        }
    }
}

// Define the function to parse the commands
void parse_commands() {
    char input[1024];

    // Read the input from the user
    printf("> ");
    fgets(input, sizeof(input), stdin);

    // Parse the input
    char *command = strtok(input, " ");
    char *args[10];
    int num_args = 0;
    while (command != NULL) {
        args[num_args++] = command;
        command = strtok(NULL, " ");
    }

    // Execute the command
    if (strcmp(args[0], "add") == 0) {
        if (num_args != 4) {
            printf("Error: Invalid number of arguments.\n");
            return;
        }

        enum device_type type;
        if (strcmp(args[2], "light") == 0) {
            type = DEVICE_TYPE_LIGHT;
        } else if (strcmp(args[2], "fan") == 0) {
            type = DEVICE_TYPE_FAN;
        } else if (strcmp(args[2], "thermostat") == 0) {
            type = DEVICE_TYPE_THERMOSTAT;
        } else {
            printf("Error: Invalid device type.\n");
            return;
        }

        enum device_state state;
        if (strcmp(args[3], "on") == 0) {
            state = DEVICE_STATE_ON;
        } else if (strcmp(args[3], "off") == 0) {
            state = DEVICE_STATE_OFF;
        } else {
            printf("Error: Invalid device state.\n");
            return;
        }

        add_device(args[1], type, state);
    } else if (strcmp(args[0], "remove") == 0) {
        if (num_args != 2) {
            printf("Error: Invalid number of arguments.\n");
            return;
        }

        remove_device(args[1]);
    } else if (strcmp(args[0], "get") == 0) {
        if (num_args != 2) {
            printf("Error: Invalid number of arguments.\n");
            return;
        }

        enum device_state state = get_device_state(args[1]);
        printf("%s is %s.\n", args[1], state == DEVICE_STATE_OFF ? "off" : "on");
    } else if (strcmp(args[0], "set") == 0) {
        if (num_args != 3) {
            printf("Error: Invalid number of arguments.\n");
            return;
        }

        enum device_state state;
        if (strcmp(args[2], "on") == 0) {
            state = DEVICE_STATE_ON;
        } else if (strcmp(args[2], "off") == 0) {
            state = DEVICE_STATE_OFF;
        } else {
            printf("Error: Invalid device state.\n");
            return;
        }

        set_device_state(args[1], state);
    } else if (strcmp(args[0], "print") == 0) {
        print_devices();
    } else if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else {
        printf("Error: Unrecognized command.\n");
    }
}

// Main function
int main() {
    // Initialize the devices
    initialize_devices();

    // Parse the commands
    while (true) {
        parse_commands();
    }

    return 0;
}