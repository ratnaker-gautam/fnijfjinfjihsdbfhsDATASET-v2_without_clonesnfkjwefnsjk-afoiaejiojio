//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 30

// Define device types
typedef enum {
    LIGHT,
    THERMOSTAT,
    SECURITY_CAMERA,
    SMART_PLUG,
    MAX_DEVICE_TYPE
} DeviceType;

// Structure to store device information
typedef struct {
    char name[MAX_NAME_LENGTH];
    DeviceType type;
    int status; // 0 for off, 1 for on
} Device;

// Global device list
Device devices[MAX_DEVICES];
int device_count = 0;

// Function prototypes
void addDevice(const char *name, DeviceType type);
void toggleDevice(const char *name);
void statusReport();
void waitForCommand();

int main() {
    // Adding some devices
    addDevice("Living Room Light", LIGHT);
    addDevice("Kitchen Thermostat", THERMOSTAT);
    addDevice("Front Door Camera", SECURITY_CAMERA);
    addDevice("Bedroom Smart Plug", SMART_PLUG);

    // Inform user to start command input
    printf("Smart Home Automation System\n");
    printf("Available commands: status, toggle <device name>, exit\n");

    waitForCommand();

    return 0;
}

// Function to add a new device to the array
void addDevice(const char *name, DeviceType type) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, name, MAX_NAME_LENGTH);
        devices[device_count].type = type;
        devices[device_count].status = 0; // By default, devices are off
        device_count++;
    } else {
        printf("Device limit reached!\n");
    }
}

// Function to toggle the status of a device
void toggleDevice(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status; // Toggle status
            printf("%s is now %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found\n", name);
}

// Function to report the status of all devices
void statusReport() {
    printf("\nDevice Status Report:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
    printf("\n");
}

// Function to wait for user commands
void waitForCommand() {
    char command[50];
    
    while (1) {
        printf("Enter command: ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline
            
            if (strcmp(command, "status") == 0) {
                statusReport();
            } else if (strncmp(command, "toggle ", 7) == 0) {
                toggleDevice(command + 7);
            } else if (strcmp(command, "exit") == 0) {
                printf("Exiting Smart Home Automation System.\n");
                break;
            } else {
                printf("Unknown command. Try 'status', 'toggle <device name>', or 'exit'.\n");
            }
        }
    }
}