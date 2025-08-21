//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of devices
#define MAX_DEVICES 10

// Define the maximum length of a device name
#define MAX_DEVICE_NAME_LENGTH 20

// Define the maximum length of a command
#define MAX_COMMAND_LENGTH 50

// Define the structure for a device
typedef struct {
    char name[MAX_DEVICE_NAME_LENGTH];
    bool isOn;
} Device;

// Define the structure for a command
typedef struct {
    char deviceName[MAX_DEVICE_NAME_LENGTH];
    char command[MAX_COMMAND_LENGTH];
} Command;

// Define the main function
int main() {
    // Initialize the devices
    Device devices[MAX_DEVICES];
    for (int i = 0; i < MAX_DEVICES; i++) {
        strcpy(devices[i].name, "Device ");
        sprintf(&devices[i].name[8], "%d", i + 1);
        devices[i].isOn = false;
    }

    // Initialize the command buffer
    Command commandBuffer;
    strcpy(commandBuffer.deviceName, "");
    strcpy(commandBuffer.command, "");

    // Main loop
    while (true) {
        // Print the current state of the devices
        printf("Current state:\n");
        for (int i = 0; i < MAX_DEVICES; i++) {
            printf("%s: %s\n", devices[i].name, devices[i].isOn? "On" : "Off");
        }

        // Get user input
        printf("Enter a command (device name:command): ");
        scanf("%s:%s", commandBuffer.deviceName, commandBuffer.command);

        // Parse the command
        bool deviceFound = false;
        for (int i = 0; i < MAX_DEVICES; i++) {
            if (strcmp(commandBuffer.deviceName, devices[i].name) == 0) {
                deviceFound = true;

                // Turn the device on or off
                if (strcmp(commandBuffer.command, "on") == 0) {
                    devices[i].isOn = true;
                } else if (strcmp(commandBuffer.command, "off") == 0) {
                    devices[i].isOn = false;
                } else {
                    printf("Invalid command for device '%s'.\n", devices[i].name);
                }

                break;
            }
        }

        // Device not found
        if (!deviceFound) {
            printf("Device '%s' not found.\n", commandBuffer.deviceName);
        }
    }

    return 0;
}