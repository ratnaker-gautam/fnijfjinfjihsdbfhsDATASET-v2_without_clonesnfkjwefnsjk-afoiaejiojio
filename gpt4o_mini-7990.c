//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef enum {
    OFF = 0,
    ON = 1
} DeviceState;

typedef struct {
    char name[50];
    DeviceState state;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, 50);
        devices[deviceCount].state = OFF;
        deviceCount++;
        printf("Device '%s' added successfully.\n", name);
    } else {
        printf("Cannot add more devices. Maximum limit reached.\n");
    }
}

void toggleDevice(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("Device '%s' is now %s.\n", devices[i].name, 
                   devices[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void statusOfDevices() {
    printf("\nCurrent Status of Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("- %s: %s\n", devices[i].name, 
               devices[i].state == ON ? "ON" : "OFF");
    }
    printf("\n");
}

void runAutomationLoop() {
    char command[100];
    char deviceName[50];

    while (1) {
        printf("Smart Home Automation - Enter command (add, toggle, status, exit): ");
        fgets(command, 100, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "add") == 0) {
            printf("Enter device name to add: ");
            fgets(deviceName, 50, stdin);
            deviceName[strcspn(deviceName, "\n")] = 0;  // Remove newline
            addDevice(deviceName);
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter device name to toggle: ");
            fgets(deviceName, 50, stdin);
            deviceName[strcspn(deviceName, "\n")] = 0;  // Remove newline
            toggleDevice(deviceName);
        } else if (strcmp(command, "status") == 0) {
            statusOfDevices();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation.\n");
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }
}

int main() {
    printf("Welcome to Smart Home Automation System!\n");

    // Pre-add some devices for testing
    addDevice("Living Room Light");
    addDevice("Kitchen Light");
    addDevice("Thermostat");
    addDevice("Security Alarm");

    runAutomationLoop();

    return 0;
}