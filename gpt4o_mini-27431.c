//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int status; // 0 = off, 1 = on
} Device;

// Function prototypes
void initializeDevices(Device devices[], int count);
void displayStatus(Device devices[], int count);
void toggleDevice(Device *device);
void executeCommand(Device devices[], int count, char* command);

int main() {
    Device smartHome[MAX_DEVICES];
    int deviceCount = 5; // Let’s assume we have 5 devices

    initializeDevices(smartHome, deviceCount);

    char command[100];
    printf("Welcome to the Smart Home Automation System in a Post-Apocalyptic World!\n");
    printf("You can control your devices with commands like: 'status', 'toggle <device_name>', or 'exit'.\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "status") == 0) {
            displayStatus(smartHome, deviceCount);
        } else if (strncmp(command, "toggle", 6) == 0) {
            char *deviceName = command + 7; // Move past 'toggle '
            toggleDeviceByName(smartHome, deviceCount, deviceName);
        } else if (strcmp(command, "exit") == 0) {
            printf("Shutting down the Smart Home System…\n");
            break;
        } else {
            printf("Unknown command! Try again.\n");
        }
    }

    return 0;
}

void initializeDevices(Device devices[], int count) {
    const char *predefinedNames[] = {
        "Solar Light", "Water Purifier", "Generator", "Heater", "Radar Scanner"
    };

    for (int i = 0; i < count; i++) {
        strncpy(devices[i].name, predefinedNames[i], MAX_NAME_LENGTH);
        devices[i].status = 0; // All devices start off
    }
}

void displayStatus(Device devices[], int count) {
    printf("\nCurrent Device Status:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

void toggleDeviceByName(Device devices[], int count, char* name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            toggleDevice(&devices[i]);
            return;
        }
    }
    printf("Device '%s' not found!\n", name);
}

void toggleDevice(Device *device) {
    device->status = !device->status; // Switch between 0 and 1
    printf("Toggled %s to %s.\n", device->name, device->status ? "ON" : "OFF");
}