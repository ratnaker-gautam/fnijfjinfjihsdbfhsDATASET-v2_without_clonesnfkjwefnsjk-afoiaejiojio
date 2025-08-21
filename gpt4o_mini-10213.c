//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    int status; // 0: off, 1: on
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, 49);
        devices[deviceCount].status = 0; // init as OFF
        deviceCount++;
        printf("Device '%s' added successfully.\n", name);
    } else {
        printf("Device limit reached! Cannot add more devices.\n");
    }
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("Device '%s' is now %s.\n", name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found!\n", name);
}

void showDevices() {
    printf("Devices in the system:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("- %s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

void handleUserInput() {
    char command[100];
    char deviceName[50];

    while (1) {
        printf("\nEnter command (add, toggle, show, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "add") == 0) {
            printf("Enter device name: ");
            fgets(deviceName, sizeof(deviceName), stdin);
            deviceName[strcspn(deviceName, "\n")] = 0; // Remove newline
            addDevice(deviceName);
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter device name: ");
            fgets(deviceName, sizeof(deviceName), stdin);
            deviceName[strcspn(deviceName, "\n")] = 0; // Remove newline
            toggleDevice(deviceName);
        } else if (strcmp(command, "show") == 0) {
            showDevices();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the smart home automation system.\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Smart Home Automation System!\n");

    // Prepopulate some devices
    addDevice("Living Room Light");
    addDevice("Thermostat");
    addDevice("Front Door Lock");
    addDevice("Garage Door");

    handleUserInput();

    return 0;
}